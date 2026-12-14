/* Emit the assembler record for a symbol and its encoded type. */
#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "declarator_types.h"
#include "driver_diagnostics.h"
#include "label_text.h"
#include "driver_streams.h"
#include "type_queries.h"
#include "record_copy.h"
#include "options_file.h"
#include "symbol_kinds.h"
#include "object_type_encoding.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char global_record_directive[];
int put_type_record_reference(SdsSymbol *record);
extern char type_record_directive[];
char push_object_mode(char);
extern int scope_stack_base;
extern char symbol_record_directive[];
void pop_object_mode(void);
extern char object_mode;
extern char plus_one_text[];
extern int saved_register_bytes;
int symbol_debug_flags(const SdsSymbol *symbol, int kind, int check_name);
SdsObjectRecordHeader *reset_object_record_encoding(SdsObjectRecordHeader *);
extern int encoded_name_length;
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern char str_toobj_no_barg[];
char *cxx_function_signature_text(SdsSymbol *);
extern char str_argument_types_too_long_for_func[];
int header_is_function(SdsTypeHeader *type_header);
extern char str_linker_may_not_correctly_resolve[];
unsigned int descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern char str_toobj_memptr[];
extern int member_pointer_index;
char *cxx_class_name_text(SdsSymbol *);
extern char str_could_not_encode_class_name[];
int encode_member_pointer(const SdsTypeDescriptor *, unsigned char *, int, int);
extern char str_could_not_encode_member_pointer_f[];
extern char str_could_not_encode_class_name_3[];
int add_encoded_name_words(SdsObjectRecordHeader *, unsigned int *, const unsigned char *, int);
int derivation_entry_count(SdsTypeHeader *type_header);
extern int register_mask_flagged;
int register_mask_cost(int, int);
extern char str_toobj_no_opts[];
int encoded_word_count(const SdsObjectRecordHeader *, const unsigned int *);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char object_location_kind_format[];
extern char record_comma_text[];
extern char str_stdin[];
extern char quote_newline_text[];

enum {
  OBJECT_ENCODED_FRAME_SYMBOL = 106,
  OBJECT_LOCATION_FRAME = 2,
  OBJECT_LOCATION_NESTED_FRAME = 3,
  OBJECT_COUNT_CALLEE_POP_MARKER = 0x10000,
  OBJECT_SYMBOL_LABEL_PLUS_ONE = 0x40000,
  OBJECT_SYMBOL_FRAME_MODE = 0x100000,
  OBJECT_LOCATION_REGISTER_SAVE = 0x20000000u
};

#define OBJECT_LOCATION_PAYLOAD_MASK 0x0fffffffu
#define OBJECT_TYPE_REFERENCE 0x80000000u

typedef struct SdsObjectRecordScope {
  int symbol_class;
  int global_record;
  int type_record;
} SdsObjectRecordScope;

typedef struct SdsObjectRecordEncoding {
  SdsObjectRecordHeader header;
  unsigned int words[OBJECT_TYPE_WORD_LIMIT];
  SdsSymbol *type_records[OBJECT_TYPE_WORD_LIMIT];
} SdsObjectRecordEncoding;

/* Select the assembler directive and update the nested symbol mode. */
static int begin_object_record(SdsSymbol *record, int second_pass, SdsObjectRecordScope *scope)
{
  int symbol_class = record->record_class;

  switch ( symbol_class )
  {
    case SDS_SYMBOL_EXTERNAL_DECLARATION:
    case SDS_SYMBOL_DEFINITION:
    case SDS_SYMBOL_FUNCTION_ENTRY:
      if ( symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && (record->lookup_scope || (record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 || symbol_class == SDS_SYMBOL_FUNCTION_ENTRY && second_pass) )
        goto check_debug_symbol_emission;
      scope->global_record = 1;
      lib_fputs(global_record_directive, asm_output);
      if ( symbol_class == SDS_SYMBOL_FUNCTION_ENTRY )
        symbol_class = SDS_SYMBOL_DEFINITION;
      break;
    case SDS_SYMBOL_FORMAL_LIST:
    case SDS_SYMBOL_STRUCT_TAG:
    case SDS_SYMBOL_UNION_TAG:
    case SDS_SYMBOL_ENUM_TAG:
      put_type_record_reference(record);
      scope->type_record = 1;
      lib_fputs(type_record_directive, asm_output);
      if ( symbol_class != SDS_SYMBOL_FORMAL_LIST )
        break;
      if ( (record->flags & OBJECT_SYMBOL_FRAME_MODE) != 0 )
        goto enter_nested_object_mode;
      push_object_mode(0);
      ++scope_stack_base;
      break;
    default:
check_debug_symbol_emission:
      if ( !compiler_options.emit_debug_info && second_pass )
        return 0;
      if ( !compiler_options.emit_debug_info && symbol_class != SDS_SYMBOL_PRIMARY_SOURCE && !record->lookup_scope && (record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 )
        symbol_class = SDS_SYMBOL_DEFINITION;
      lib_fputs(symbol_record_directive, asm_output);
      switch ( symbol_class )
      {
        case SDS_SYMBOL_FORMAL_END:
          if ( scope_stack_base )
          {
            pop_object_mode();
            --scope_stack_base;
          }
          else
          {
            pop_object_mode();
          }
          break;
        case SDS_SYMBOL_FUNCTION_ENTRY:
          if ( (record->flags & OBJECT_SYMBOL_FRAME_MODE) != 0 )
enter_nested_object_mode:
            push_object_mode(1);
          else
            push_object_mode(0);
          break;
        case SDS_SYMBOL_FUNCTION_EXIT:
          pop_object_mode();
          break;
      }
      break;
  }
  check_stream_error(asm_output);
  scope->symbol_class = symbol_class;
  return 1;
}

/* Emit the value or label, storage description and source position. */
static void write_object_record_location(SdsSymbol *record, const SdsObjectRecordScope *scope)
{
  int symbol_class = scope->symbol_class;
  int storage_flags_word;
  int symbol_value;

  int record_class = symbol_class;
  if ( symbol_class == SDS_SYMBOL_FRAME_OBJECT && object_mode && !scope_stack_base )
    record_class = OBJECT_ENCODED_FRAME_SYMBOL;
  if ( symbol_class >= 8 && symbol_class <= 95 || symbol_class == SDS_SYMBOL_EXTERNAL_DECLARATION )
  {
    put_label(ccm_symbol_text(record));
    if ( (record->flags & OBJECT_SYMBOL_LABEL_PLUS_ONE) != 0 )
      lib_fputs(plus_one_text, asm_output);
  }
  else if ( symbol_class == SDS_SYMBOL_FORMAL_LIST )
  {
    if ( compiler_options.omit_formal_parameter_byte_count )
      put_signed_number(record->payload & 1);
    else
      put_signed_number(record->payload & 0x1FFFF);
  }
  else
  {
    symbol_value = record->payload;
    if ( object_mode && !compiler_options.use_fixed_frame_layout && record_class == OBJECT_ENCODED_FRAME_SYMBOL && symbol_value < 0 )
      symbol_value -= saved_register_bytes;
    put_signed_number(symbol_value);
  }
  stream_write_byte(asm_output, ',');
  storage_flags_word = symbol_debug_flags(record, symbol_class, scope->global_record);
  put_number(record_class | (storage_flags_word << 16));
  stream_write_byte(asm_output, ',');
  check_stream_error(asm_output);
  put_number(record->saved_token_position);
}

/* Keep host type references separate from words in the object format. */
static void encode_object_record_type(SdsSymbol *record, const SdsObjectRecordScope *scope,
                                     SdsObjectRecordEncoding *encoding)
{
  int symbol_class = scope->symbol_class;
  int reference_count = 0;
  SdsTypeHeader type_header;
  SdsTypeHeader destination;
  SdsFunctionDescriptor *function_descriptor;
  SdsTypeDescriptor *member_descriptor;
  SdsTypeDescriptor *aggregate_descriptor;
  const char *warned_name;
  const char *class_name_text;
  const char *aggregate_name_text;
  int array_mode_word;
  int derivation_kind;
  unsigned int derivation_word;

  reset_object_record_encoding(&encoding->header);
  encoded_name_length = 0;
  if ( !(record->flags & SDS_SYMBOL_HAS_TYPE_RECORD) )
    return;
  copy_type_header(&type_header, &record->type_header);
  if ( (type_header.kind_qualifiers & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS) != 0 && (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR )
    type_header.kind_qualifiers ^= CCM1Q_TYPE_BASE_MASK;
  type_header.kind_qualifiers &= ~CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
  while ( 1 )
  {
    derivation_kind = ccm_derivation_kind(&type_header);
    if ( !derivation_kind )
      break;
    derivation_word = 0;
    if ( derivation_kind == SDS_DERIVATION_ARRAY )
    {
      ccm_header_base_step(&type_header, &destination);
      array_mode_word = ccm_header_mode_word(&type_header);
      derivation_word = array_mode_word / backend_type_size_bytes(&destination);
    }
    else if ( derivation_kind == SDS_DERIVATION_FUNCTION )
    {
      function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&type_header);
      encoding->type_records[reference_count] = (SdsSymbol *)function_descriptor;
      if ( !function_descriptor )
        report_internal_error(str_toobj_no_barg);
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_argument_types(function_descriptor, encoded_name_buffer,
                                                    encoded_name_length, OBJECT_ENCODED_NAME_CAPACITY,
                                                    symbol_class == SDS_SYMBOL_EXTERNAL_DECLARATION);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          if ( symbol_class == SDS_SYMBOL_MEMBER && header_is_function(&record->type_header) && (record->member_function_flags & (SDS_MEMBER_CONSTRUCTOR | SDS_MEMBER_DESTRUCTOR |
                                             SDS_MEMBER_CONVERSION_OPERATOR)) != 0 )
          {
            warned_name = cxx_function_signature_text(record);
            report_single_text_warning(str_argument_types_too_long_for_func, warned_name);
          }
          else
          {
            warned_name = record->name;
            report_single_text_warning(str_argument_types_too_long_for_func, record->name);
          }
          report_single_text_warning(str_linker_may_not_correctly_resolve, warned_name);
        }
      }
      if ( scope->global_record || !compiler_options.emit_debug_info )
      {
        if ( scope->global_record )
        {
          derivation_word = descriptor_argument_count(function_descriptor);
          if ( (function_descriptor->flags_and_parameter_count & SDS_FUNCTION_CALLEE_POPS_ARGUMENTS) != 0 && !derivation_word )
            derivation_word = OBJECT_COUNT_CALLEE_POP_MARKER;
        }
      }
      else if ( (function_descriptor->flags_and_parameter_count & SDS_FUNCTION_UNCHECKED_PARAMETERS) == 0 || ((unsigned char)function_descriptor->declaration_flags & 8) == 0 )
      {
        derivation_word = reference_count++ | OBJECT_TYPE_REFERENCE;
      }
    }
    else if ( (derivation_kind & (SDS_DERIVATION_REFERENCE | SDS_DERIVATION_MEMBER_POINTER)) != 0 )
    {
      member_descriptor = 0;
      if ( (derivation_kind & SDS_DERIVATION_MEMBER_POINTER) != 0 )
      {
        member_descriptor = struct_descriptor(&type_header);
        encoding->type_records[reference_count] = (SdsSymbol *)member_descriptor;
        if ( !member_descriptor )
          report_internal_error(str_toobj_memptr);
        if ( compiler_options.emit_debug_info )
          derivation_word = reference_count++ | OBJECT_TYPE_REFERENCE;
      }
      member_pointer_index = derivation_word;
      derivation_word = derivation_kind;
      derivation_kind = OBJECT_TYPE_MEMBER_POINTER;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((SdsSymbol *)member_descriptor, (char *)encoded_name_buffer, encoded_name_length, OBJECT_ENCODED_NAME_CAPACITY);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          class_name_text = cxx_class_name_text((SdsSymbol *)member_descriptor);
          report_warning_with_two_texts(str_could_not_encode_class_name, class_name_text, record->name);
        }
      }
      if ( member_descriptor )
      {
        if ( encoded_name_length != -1 )
        {
          encoded_name_length = encode_member_pointer(member_descriptor, encoded_name_buffer, encoded_name_length, OBJECT_ENCODED_NAME_CAPACITY);
          if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION )
            report_single_text_warning(str_could_not_encode_member_pointer_f, record->name);
        }
      }
    }
    if ( !add_type_derivation_word(&encoding->header, encoding->words, derivation_kind, derivation_word) )
      goto reset_unencoded_type_record;
    ccm_header_base_step(&type_header, &type_header);
  }
  derivation_word = 0;
  if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= CCM1Q_TYPE_KIND_ENUM && (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= CCM1Q_TYPE_KIND_UNION )
  {
    if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_BIT_FIELD )
    {
      derivation_word = ccm_header_mode_word(&type_header);
    }
    else
    {
      aggregate_descriptor = struct_descriptor(&type_header);
      encoding->type_records[reference_count] = (SdsSymbol *)aggregate_descriptor;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((SdsSymbol *)aggregate_descriptor, (char *)encoded_name_buffer, encoded_name_length, OBJECT_ENCODED_NAME_CAPACITY);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          aggregate_name_text = cxx_class_name_text((SdsSymbol *)aggregate_descriptor);
          report_warning_with_two_texts(str_could_not_encode_class_name_3, aggregate_name_text, record->name);
        }
      }
      if ( compiler_options.emit_debug_info && aggregate_descriptor )
        derivation_word = reference_count++ | OBJECT_TYPE_REFERENCE;
    }
  }
  if ( !add_type_base_word(&encoding->header, encoding->words, type_header.kind_qualifiers, derivation_word)
    || encoded_name_length > 0 && !add_encoded_name_words(&encoding->header, encoding->words,
        encoded_name_buffer, encoded_name_length) )
  {
reset_unencoded_type_record:
    reset_object_record_encoding(&encoding->header);
  }
}

/* Append the function frame and saved-register mask. */
static void encode_object_record_registers(SdsSymbol *record, SdsObjectRecordEncoding *encoding)
{
  SdsTypeHeader type_header;
  int registers_entry_index;
  int frame_word_index;
  int frame_entry_index;
  unsigned int registers_word;
  unsigned int saved_registers_word;

  copy_type_header(&type_header, &record->type_header);
  if ( !object_mode || compiler_options.use_fixed_frame_layout )
  {
    registers_entry_index = derivation_entry_count(&type_header);
    registers_word = type_header.derivation_table[type_header.derivation_index + 1 + registers_entry_index].polymorphic_payload;
    if ( !compiler_options.use_fixed_frame_layout && (registers_word & register_mask_flagged) != 0 )
      registers_word |= OBJECT_LOCATION_REGISTER_SAVE;
    frame_word_index = derivation_entry_count(&type_header);
    add_register_words(
      &encoding->header,
      encoding->words,
      type_header.derivation_table[type_header.derivation_index + frame_word_index].polymorphic_payload,
      registers_word);
  }
  else
  {
    frame_entry_index = derivation_entry_count(&type_header);
    saved_registers_word = type_header.derivation_table[type_header.derivation_index + 1 + frame_entry_index].polymorphic_payload;
    saved_register_bytes = register_mask_cost(saved_registers_word, (record->flags & SDS_INTERRUPT_WITHOUT_FRAME_POINTER) != 0);
    if ( (saved_registers_word & register_mask_flagged) != 0 )
      add_register_words(&encoding->header, encoding->words, 0, saved_registers_word | OBJECT_LOCATION_REGISTER_SAVE);
    else
      add_register_words(&encoding->header, encoding->words, 0, saved_registers_word);
  }
}

/* Append the location of a split object piece. */
static void encode_object_record_piece(const SdsSymbol *record, SdsObjectRecordEncoding *encoding)
{
  int padding_words;
  int option_word_count;
  int register_offset;
  unsigned int derivation_word;

  if ( encoded_word_count(&encoding->header, encoding->words) + 1 > OBJECT_TYPE_WORD_LIMIT )
    report_internal_error(str_toobj_no_opts);
  if ( record->payload )
  {
    option_word_count = encoded_word_count(&encoding->header, encoding->words);
    padding_words = option_word_count - encoding->header.word_count;
    while ( padding_words-- )
      encoding->words[encoding->header.word_count++] = 0;
    derivation_word = record->payload;
    if ( object_mode && !scope_stack_base && ((derivation_word >> OBJECT_TYPE_WORD_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK) == OBJECT_LOCATION_FRAME )
    {
      register_offset = derivation_word & OBJECT_LOCATION_PAYLOAD_MASK | ((derivation_word & 0x8000000) == 0 ? 0 : 0xF0000000);
      if ( !compiler_options.use_fixed_frame_layout && register_offset < 0 )
        register_offset -= saved_register_bytes;
      derivation_word = (register_offset & OBJECT_LOCATION_PAYLOAD_MASK) | (OBJECT_LOCATION_NESTED_FRAME << OBJECT_TYPE_WORD_MODE_SHIFT);
    }
    encoding->words[encoding->header.word_count++] = derivation_word;
  }
}

/* Write encoded type words and substitute labels for recorded type references. */
static void write_object_record_words(const SdsObjectRecordEncoding *encoding)
{
  int word_index;

  stream_write_byte(asm_output, ',');
  put_number(encoding->header.encoding_flags);
  for ( word_index = 0; encoding->header.word_count > word_index; ++word_index )
  {
    unsigned int word = encoding->words[word_index];
    stream_write_byte(asm_output, ',');
    if ( !(word & OBJECT_TYPE_REFERENCE) )
    {
      if ( word && (word & (OBJECT_TYPE_REFERENCE | OBJECT_LOCATION_PAYLOAD_MASK)) == 0 )
      {
        lib_fprintf(asm_output, object_location_kind_format, (word >> OBJECT_TYPE_WORD_MODE_SHIFT) & OBJECT_TYPE_MODE_MASK);
        check_stream_error(asm_output);
      }
      else
      {
        put_number((signed int)word);
      }
    }
    else if ( put_type_record_reference(encoding->type_records[word & OBJECT_LOCATION_PAYLOAD_MASK]) )
    {
      stream_write_byte(asm_output, '|');
      put_number(word & ~OBJECT_LOCATION_PAYLOAD_MASK);
    }
  }
}

/* Close the record with its label range and quoted symbol name. */
static void finish_object_record(SdsSymbol *record, const SdsObjectRecordScope *scope)
{
  int symbol_class = scope->symbol_class;
  const char *cxx_signature_text;
  FILE *output_stream;
  int name_char;
  const unsigned char *name_cursor;

  if ( symbol_class == SDS_SYMBOL_FUNCTION_EXIT && record->generated_label )
  {
    stream_write_byte(asm_output, ',');
    put_stmt_label(record->generated_label + 1);
    stream_write_byte(asm_output, '-');
    if ( (record->flags & SDS_SYMBOL_SOURCE_LABEL) != 0 )
      put_stmt_label(record->generated_label);
    else
      put_internal_label(record->generated_label);
    check_stream_error(asm_output);
  }
  lib_fputs(record_comma_text, asm_output);
  stream_write_byte(asm_output, '"');
  if ( (record->flags & SDS_SYMBOL_HAS_TYPE_RECORD) != 0 && (record->name[0] || compiler_options.dialect && symbol_class == SDS_SYMBOL_MEMBER) )
  {
    if ( symbol_class >= 1 && symbol_class <= 15 || symbol_class == SDS_SYMBOL_FUNCTION_ENTRY || symbol_class == SDS_SYMBOL_OVERLOAD_SET )
    {
      put_label(record->name);
    }
    else
    {
      if ( compiler_options.use_stdin_source_name && symbol_class == SDS_SYMBOL_PRIMARY_SOURCE )
      {
        lib_fputs(str_stdin, asm_output);
      }
      else if ( compiler_options.dialect
             && symbol_class == SDS_SYMBOL_MEMBER
             && header_is_function(&record->type_header)
             && (record->member_function_flags & (SDS_MEMBER_CONSTRUCTOR | SDS_MEMBER_DESTRUCTOR |
                                             SDS_MEMBER_CONVERSION_OPERATOR)) != 0 )
      {
        output_stream = asm_output;
        cxx_signature_text = cxx_function_signature_text(record);
        lib_fputs(cxx_signature_text, output_stream);
      }
      else
      {
        for ( name_cursor = (const unsigned char *)record->name; ; ++name_cursor )
        {
          name_char = (char)*name_cursor;
          if ( !*name_cursor )
            break;
          if ( name_char == '"' || name_char == '\\'  )
          {
            stream_write_byte(asm_output, '\\');
          }
          stream_write_byte(asm_output, name_char);
        }
      }
      check_stream_error(asm_output);
    }
  }
  else if ( compiler_options.emit_debug_labels && !scope->type_record && record->generated_label )
  {
    if ( (record->flags & SDS_SYMBOL_SOURCE_LABEL) != 0 )
      put_stmt_label(record->generated_label);
    else
      put_internal_label(record->generated_label);
  }
  lib_fputs(quote_newline_text, asm_output);
  check_stream_error(asm_output);
}

void emit_object_record(SdsSymbol *record, int second_pass)
{
  SdsObjectRecordScope scope = {0};
  SdsObjectRecordEncoding encoding;

  if (!begin_object_record(record, second_pass, &scope))
    return;
  write_object_record_location(record, &scope);
  decay_parameter_type(record);
  encode_object_record_type(record, &scope, &encoding);

  if (scope.symbol_class == SDS_SYMBOL_FUNCTION_ENTRY)
    encode_object_record_registers(record, &encoding);
  else if (scope.symbol_class == SDS_SYMBOL_OBJECT_PIECE)
    encode_object_record_piece(record, &encoding);
  write_object_record_words(&encoding);
  finish_object_record(record, &scope);

  if (record->record_class == SDS_SYMBOL_FUNCTION_ENTRY &&
      !(record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) && !second_pass)
    emit_object_record(record, 1);
}
