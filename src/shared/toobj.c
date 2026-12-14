/* Emit the assembler record for a symbol and its encoded type. */
#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
#include "object_type_encoding.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char global_record_directive[];
extern FILE *asm_output;
int put_type_record_reference(SdsSymbol *record);
extern char type_record_directive[];
char push_object_mode(char);
extern int scope_stack_base;
extern char symbol_record_directive[];
void pop_object_mode(void);
int check_output_stream(int);
extern char object_mode;
unsigned char *ccm_symbol_text(int);
int put_label(char *Buffer);
extern char plus_one_text[];
int put_signed_number(signed int);
extern int saved_register_bytes;
int lib_flsbuf(int Ch, FILE *File);
int symbol_debug_flags(const SdsSymbol *symbol, int kind, int check_name);
int put_number(signed int);
int decay_parameter_type(int);
SdsObjectRecordHeader *reset_object_record_encoding(SdsObjectRecordHeader *);
extern int encoded_name_length;
int copy_words8(unsigned int *, unsigned int *);
int ccm_derivation_kind(SdsTypeHeader *type_header);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
int backend_type_size_bytes(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_toobj_no_barg[];
int encode_argument_types(SdsSymbol *, int, int, int, int);
extern char encoded_name_buffer;
char *cxx_function_signature_text(SdsSymbol *);
int report_format_0x12(char *Format, int);
extern char str_argument_types_too_long_for_func[];
int header_is_function(SdsTypeHeader *type_header);
extern char str_linker_may_not_correctly_resolve[];
unsigned int descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
extern char str_toobj_memptr[];
extern int member_pointer_index;
int encode_class_name(int, int, int, int);
char *cxx_class_name_text(SdsSymbol *);
int report_warning_with_two_texts(char *Format, int, int);
extern char str_could_not_encode_class_name[];
int encode_member_pointer(const SdsTypeDescriptor *, unsigned char *, int, int);
extern char str_could_not_encode_member_pointer_f[];
extern char str_could_not_encode_class_name_3[];
int add_encoded_name_words(SdsObjectRecordHeader *, unsigned int *, const unsigned char *, int);
int derivation_entry_count(SdsTypeHeader *type_header);
extern int register_mask_flagged;
int add_register_words(SdsObjectRecordHeader *header, unsigned int *words, unsigned int frame_word, unsigned int register_word);
int register_mask_cost(int, int);
extern char str_toobj_no_opts[];
int encoded_word_count(const SdsObjectRecordHeader *, const unsigned int *);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char object_location_kind_format[];
int put_stmt_label(unsigned int);
int put_internal_label(unsigned int);
extern char record_comma_text[];
extern char str_stdin[];
extern char quote_newline_text[];
int toobj(int symbol, int second_pass)
{
  int result;
  char *symbol_label_text;
  int storage_flags_word;
  signed int array_mode_word;
  SdsFunctionDescriptor *function_descriptor;
  int class_name_text;
  SdsTypeDescriptor *aggregate_descriptor;
  int aggregate_name_text;
  int frame_entry_index;
  int registers_entry_index;
  int frame_word_index;
  int option_word_count;
  const char *cxx_signature_text;
  FILE *output_stream;
  int name_char;
  const unsigned char *name_cursor;
  signed int register_offset;
  int padding_words;
  unsigned int registers_word;
  unsigned int saved_registers_word;
  int warned_name;
  signed int symbol_value;
  SdsTypeHeader destination;
  SdsFunctionDescriptor *encoded_words[128];
  int is_type_record;
  unsigned int derivation_word;
  int is_global_record;
  int word_index;
  int symbol_class;
  SdsTypeDescriptor *member_descriptor;
  SdsTypeHeader type_header;
  SdsObjectRecordHeader object_header;
  SdsSymbol *record = (SdsSymbol *)symbol;
  int derivation_kind;
  int record_class;

  is_global_record = 0;
  is_type_record = 0;
  symbol_class = record->record_class;
  switch ( symbol_class )
  {
    case SDS_SYMBOL_EXTERNAL_DECLARATION:
    case SDS_SYMBOL_DEFINITION:
    case SDS_SYMBOL_FUNCTION_ENTRY:
      if ( symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && (record->lookup_scope || (record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 || symbol_class == SDS_SYMBOL_FUNCTION_ENTRY && second_pass) )
        goto check_debug_symbol_emission;
      is_global_record = 1;
      lib_fputs(global_record_directive, asm_output);
      if ( symbol_class == SDS_SYMBOL_FUNCTION_ENTRY )
        symbol_class = SDS_SYMBOL_DEFINITION;
      break;
    case SDS_SYMBOL_FORMAL_LIST:
    case SDS_SYMBOL_STRUCT_TAG:
    case SDS_SYMBOL_UNION_TAG:
    case SDS_SYMBOL_ENUM_TAG:
      put_type_record_reference(record);
      is_type_record = 1;
      lib_fputs(type_record_directive, asm_output);
      if ( symbol_class != SDS_SYMBOL_FORMAL_LIST )
        break;
      if ( (record->flags & 0x100000u) != 0 )
        goto enter_nested_object_mode;
      push_object_mode(0);
      ++scope_stack_base;
      break;
    default:
check_debug_symbol_emission:
      result = compiler_options.emit_debug_info;
      if ( !compiler_options.emit_debug_info && second_pass )
        return result;
      if ( !compiler_options.emit_debug_info && symbol_class != 112 && !record->lookup_scope && (record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 )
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
          if ( (record->flags & 0x100000u) != 0 )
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
  check_output_stream((int)asm_output);
  record_class = symbol_class;
  if ( symbol_class == SDS_SYMBOL_FRAME_OBJECT && object_mode && !scope_stack_base )
    record_class = 106;
  if ( symbol_class >= 8 && symbol_class <= 95 || symbol_class == SDS_SYMBOL_EXTERNAL_DECLARATION )
  {
    symbol_label_text = (char *)ccm_symbol_text(symbol);
    put_label(symbol_label_text);
    if ( (record->flags & 0x40000u) != 0 )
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
    if ( object_mode && !compiler_options.use_fixed_frame_layout && record_class == 106 && symbol_value < 0 )
      symbol_value -= saved_register_bytes;
    put_signed_number(symbol_value);
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(',', asm_output);
  else
    *asm_output->_ptr++ = ',';
  storage_flags_word = symbol_debug_flags(record, symbol_class, is_global_record);
  put_number(record_class | (storage_flags_word << 16));
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(',', asm_output);
  else
    *asm_output->_ptr++ = ',';
  check_output_stream((int)asm_output);
  put_number(record->saved_token_position);
  decay_parameter_type(symbol);
  reset_object_record_encoding(&object_header);
  word_index = 0;
  encoded_name_length = 0;
  if ( (record->flags & SDS_SYMBOL_HAS_TYPE_RECORD) == 0 )
    goto reset_unencoded_type_record;
  copy_words8((unsigned int *)&type_header, (unsigned int *)&record->type_header);
  if ( (type_header.kind_qualifiers & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS) != 0 && (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR )
    type_header.kind_qualifiers ^= CCM1Q_TYPE_BASE_MASK;
  type_header.kind_qualifiers &= ~CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
  while ( 1 )
  {
    derivation_kind = ccm_derivation_kind(&type_header);
    if ( !derivation_kind )
      break;
    derivation_word = 0;
    if ( derivation_kind == 3 )
    {
      ccm_header_base_step(&type_header, &destination);
      array_mode_word = ccm_header_mode_word(&type_header);
      derivation_word = array_mode_word / backend_type_size_bytes(&destination);
    }
    else if ( derivation_kind == 2 )
    {
      function_descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&type_header);
      encoded_words[word_index + 64] = function_descriptor;
      if ( !encoded_words[word_index + 64] )
        ccm_template_error(str_toobj_no_barg);
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_argument_types((SdsSymbol *)encoded_words[word_index + 64], (int)&encoded_name_buffer, encoded_name_length, 256, symbol_class);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          if ( symbol_class == SDS_SYMBOL_MEMBER && header_is_function(&record->type_header) && (record->member_function_flags & 0x1C) != 0 )
          {
            warned_name = cxx_function_signature_text(record);
            report_format_0x12(str_argument_types_too_long_for_func, warned_name);
          }
          else
          {
            warned_name = (int)record->name;
            report_format_0x12(str_argument_types_too_long_for_func, (int)record->name);
          }
          report_format_0x12(str_linker_may_not_correctly_resolve, warned_name);
        }
      }
      if ( is_global_record || !compiler_options.emit_debug_info )
      {
        if ( is_global_record )
        {
          derivation_word = descriptor_argument_count(encoded_words[word_index + 64]);
          if ( (encoded_words[word_index + 64]->flags_and_parameter_count & 2) != 0 && !derivation_word )
            derivation_word = 0x10000;
        }
      }
      else if ( (encoded_words[word_index + 64]->flags_and_parameter_count & 0x80000000) == 0 || ((unsigned char)encoded_words[word_index + 64]->declaration_flags & 8) == 0 )
      {
        derivation_word = word_index++ | 0x80000000;
      }
    }
    else if ( (derivation_kind & 0x18) != 0 )
    {
      member_descriptor = 0;
      if ( (derivation_kind & 0x10) != 0 )
      {
        member_descriptor = struct_descriptor(&type_header);
        encoded_words[word_index + 64] = (SdsFunctionDescriptor *)member_descriptor;
        if ( !encoded_words[word_index + 64] )
          ccm_template_error(str_toobj_memptr);
        if ( compiler_options.emit_debug_info )
          derivation_word = word_index++ | 0x80000000;
      }
      member_pointer_index = derivation_word;
      derivation_word = derivation_kind;
      derivation_kind = 1;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((int)member_descriptor, (int)&encoded_name_buffer, encoded_name_length, 256);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          class_name_text = (int)cxx_class_name_text((SdsSymbol *)member_descriptor);
          report_warning_with_two_texts(str_could_not_encode_class_name, class_name_text, (int)record->name);
        }
      }
      if ( member_descriptor )
      {
        if ( encoded_name_length != -1 )
        {
          encoded_name_length = encode_member_pointer(member_descriptor, &encoded_name_buffer, encoded_name_length, 256);
          if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION )
            report_format_0x12(str_could_not_encode_member_pointer_f, (int)record->name);
        }
      }
    }
    if ( !add_type_derivation_word(&object_header, (unsigned int *)encoded_words, derivation_kind, derivation_word) )
      goto reset_unencoded_type_record;
    ccm_header_base_step(&type_header, &type_header);
  }
  derivation_word = 0;
  if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC )
  {
    if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_BIT_FIELD )
    {
      derivation_word = ccm_header_mode_word(&type_header);
    }
    else
    {
      aggregate_descriptor = struct_descriptor(&type_header);
      encoded_words[word_index + 64] = (SdsFunctionDescriptor *)aggregate_descriptor;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((int)encoded_words[word_index + 64], (int)&encoded_name_buffer, encoded_name_length, 256);
        if ( encoded_name_length == -1 && symbol_class != SDS_SYMBOL_EXTERNAL_DECLARATION && compiler_options.dialect )
        {
          aggregate_name_text = (int)cxx_class_name_text((SdsSymbol *)encoded_words[word_index + 64]);
          report_warning_with_two_texts(str_could_not_encode_class_name_3, aggregate_name_text, (int)record->name);
        }
      }
      if ( compiler_options.emit_debug_info && encoded_words[word_index + 64] )
        derivation_word = word_index++ | 0x80000000;
    }
  }
  if ( !add_type_base_word(&object_header, (unsigned int *)encoded_words, type_header.kind_qualifiers, derivation_word)
    || encoded_name_length > 0 && !add_encoded_name_words(&object_header, (unsigned int *)encoded_words,
        (const unsigned char *)&encoded_name_buffer, encoded_name_length) )
  {
reset_unencoded_type_record:
    reset_object_record_encoding(&object_header);
  }
  if ( symbol_class == SDS_SYMBOL_FUNCTION_ENTRY )
  {
    copy_words8((unsigned int *)&type_header, (unsigned int *)&record->type_header);
    if ( !object_mode || compiler_options.use_fixed_frame_layout )
    {
      registers_entry_index = derivation_entry_count(&type_header);
      registers_word = type_header.derivation_table[type_header.derivation_index + 1 + registers_entry_index].polymorphic_payload;
      if ( !compiler_options.use_fixed_frame_layout && (registers_word & register_mask_flagged) != 0 )
        registers_word |= 0x20000000u;
      frame_word_index = derivation_entry_count(&type_header);
      add_register_words(
        &object_header,
        (unsigned int *)encoded_words,
        type_header.derivation_table[type_header.derivation_index + frame_word_index].polymorphic_payload,
        registers_word);
    }
    else
    {
      frame_entry_index = derivation_entry_count(&type_header);
      saved_registers_word = type_header.derivation_table[type_header.derivation_index + 1 + frame_entry_index].polymorphic_payload;
      saved_register_bytes = register_mask_cost(saved_registers_word, (record->flags & 0x20000000u) >> 29);
      if ( (saved_registers_word & register_mask_flagged) != 0 )
        add_register_words(&object_header, (unsigned int *)encoded_words, 0, saved_registers_word | 0x20000000);
      else
        add_register_words(&object_header, (unsigned int *)encoded_words, 0, saved_registers_word);
    }
  }
  else if ( symbol_class == SDS_SYMBOL_OBJECT_PIECE )
  {
    if ( encoded_word_count(&object_header, (const unsigned int *)encoded_words) + 1 > 64 )
      ccm_template_error(str_toobj_no_opts);
    if ( record->payload )
    {
      option_word_count = encoded_word_count(&object_header, (const unsigned int *)encoded_words);
      padding_words = option_word_count - object_header.word_count;
      while ( padding_words-- )
        encoded_words[object_header.word_count++] = 0;
      derivation_word = record->payload;
      if ( object_mode && !scope_stack_base && ((derivation_word >> 28) & 7) == 2 )
      {
        register_offset = derivation_word & 0xFFFFFFF | ((derivation_word & 0x8000000) == 0 ? 0 : 0xF0000000);
        if ( !compiler_options.use_fixed_frame_layout && register_offset < 0 )
          register_offset -= saved_register_bytes;
        derivation_word = register_offset & 0xFFFFFFF | 0x30000000;
      }
      encoded_words[object_header.word_count++] = (SdsFunctionDescriptor *)derivation_word;
    }
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(',', asm_output);
  else
    *asm_output->_ptr++ = ',';
  put_number(object_header.encoding_flags);
  for ( word_index = 0; object_header.word_count > word_index; ++word_index )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(',', asm_output);
    else
      *asm_output->_ptr++ = ',';
    if ( (signed int)encoded_words[word_index] >= 0 )
    {
      if ( encoded_words[word_index] && ((unsigned int)encoded_words[word_index] & 0x8FFFFFFF) == 0 )
      {
        lib_fprintf(asm_output, object_location_kind_format, ((unsigned int)encoded_words[word_index] >> 28) & 7);
        check_output_stream((int)asm_output);
      }
      else
      {
        put_number((signed int)encoded_words[word_index]);
      }
    }
    else if ( put_type_record_reference((SdsSymbol *)encoded_words[((unsigned int)encoded_words[word_index] & 0xFFFFFFF) + 64]) )
    {
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf('|', asm_output);
      else
        *asm_output->_ptr++ = '|';
      put_number(((((unsigned int)encoded_words[word_index] >> 28) & 7) << 28) | 0x80000000);
    }
  }
  if ( symbol_class == SDS_SYMBOL_FUNCTION_EXIT && record->generated_label )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(',', asm_output);
    else
      *asm_output->_ptr++ = ',';
    put_stmt_label(record->generated_label + 1);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf('-', asm_output);
    else
      *asm_output->_ptr++ = '-';
    if ( (record->flags & SDS_SYMBOL_SOURCE_LABEL) != 0 )
      put_stmt_label(record->generated_label);
    else
      put_internal_label(record->generated_label);
    check_output_stream((int)asm_output);
  }
  lib_fputs(record_comma_text, asm_output);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf('"', asm_output);
  else
    *asm_output->_ptr++ = '"';
  if ( (record->flags & SDS_SYMBOL_HAS_TYPE_RECORD) != 0 && (record->name[0] || compiler_options.dialect && symbol_class == SDS_SYMBOL_MEMBER) )
  {
    if ( symbol_class >= 1 && symbol_class <= 15 || symbol_class == SDS_SYMBOL_FUNCTION_ENTRY || symbol_class == SDS_SYMBOL_OVERLOAD_SET )
    {
      put_label(record->name);
    }
    else
    {
      if ( compiler_options.use_stdin_source_name && symbol_class == 112 )
      {
        lib_fputs(str_stdin, asm_output);
      }
      else if ( compiler_options.dialect
             && symbol_class == SDS_SYMBOL_MEMBER
             && header_is_function(&record->type_header)
             && (record->member_function_flags & 0x1C) != 0 )
      {
        output_stream = asm_output;
        cxx_signature_text = (const char *)cxx_function_signature_text(record);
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
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf('\\', asm_output);
            else
              *asm_output->_ptr++ = '\\';
          }
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(name_char, asm_output);
          else
            *asm_output->_ptr++ = name_char;
        }
      }
      check_output_stream((int)asm_output);
    }
  }
  else if ( compiler_options.emit_debug_labels && !is_type_record && record->generated_label )
  {
    if ( (record->flags & SDS_SYMBOL_SOURCE_LABEL) != 0 )
      put_stmt_label(record->generated_label);
    else
      put_internal_label(record->generated_label);
  }
  lib_fputs(quote_newline_text, asm_output);
  check_output_stream((int)asm_output);
  result = record->record_class;
  if ( result == SDS_SYMBOL_FUNCTION_ENTRY )
  {
    result = (int)record;
    if ( (record->flags & SDS_SYMBOL_INTERNAL_LINKAGE) == 0 && !second_pass )
      return toobj(symbol, 1);
  }
  return result;
}
