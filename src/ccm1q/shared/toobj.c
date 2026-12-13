/* For the selected encoded-word variant, bit 3 at +0x08 participates in the decision to encode a
 * derivation reference. */
#include "compiler_abi.h"
#include "options_file.h"

extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char global_record_directive[];
extern FILE *asm_output;
extern int __cdecl put_type_record_reference(int);
extern char type_record_directive[];
extern char __cdecl push_object_mode(char);
extern int scope_stack_base;
extern char symbol_record_directive[];
extern void pop_object_mode();
extern int __cdecl check_output_stream(int);
extern char object_mode;
extern unsigned char *__cdecl ccm_symbol_text(int);
extern int __cdecl put_label(char *Buffer);
extern char plus_one_text[];
extern int __cdecl put_signed_number(signed int);
extern int saved_register_bytes;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern int __cdecl symbol_debug_flags(int, int, int);
extern int __cdecl put_number(signed int);
extern int __cdecl decay_parameter_type(int);
extern SdsObjectRecordHeader *__cdecl reset_object_record_encoding(SdsObjectRecordHeader *);
extern int encoded_name_length;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_toobj_no_barg[];
extern int __cdecl encode_argument_types(SdsSymbol *, int, int, int, int);
extern char encoded_name_buffer;
extern char *__cdecl cxx_function_signature_text(SdsSymbol *);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_argument_types_too_long_for_func[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_linker_may_not_correctly_resolve[];
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char str_toobj_memptr[];
extern int member_pointer_index;
extern int __cdecl encode_class_name(int, int, int, int);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern int __cdecl report_warning_with_two_texts(char *Format, int, int);
extern char str_could_not_encode_class_name[];
extern int __cdecl encode_member_pointer(const SdsTypeDescriptor *, unsigned char *, int, int);
extern char str_could_not_encode_member_pointer_f[];
extern int __cdecl add_type_derivation_word(int, int, int, int);
extern char str_could_not_encode_class_name_3[];
extern int __cdecl add_type_base_word(int, int, short, int);
extern int __cdecl add_encoded_name_words(SdsObjectRecordHeader *, unsigned int *, const unsigned char *, int);
extern int __cdecl derivation_entry_count(SdsTypeHeader *type_header);
extern int register_mask_flagged;
extern int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words, unsigned int frame_word, unsigned int register_word);
extern int __cdecl register_mask_cost(int, int);
extern char str_toobj_no_opts[];
extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *, const unsigned int *);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_28[];
extern int __cdecl put_stmt_label(unsigned int);
extern int __cdecl put_internal_label(unsigned int);
extern char record_comma_text[];
extern char str_stdin[];
extern char quote_newline_text[];
int __cdecl toobj(int symbol, int second_pass);

int __cdecl toobj(int symbol, int second_pass)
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
  unsigned char *name_cursor;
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
  int symbol_view;
  int derivation_kind;
  int record_class;

  is_global_record = 0;
  symbol_view = symbol;
  is_type_record = 0;
  symbol_class = *(char *)(symbol + 20);
  switch ( symbol_class )
  {
    case 1:
    case 8:
    case 16:
      if ( symbol_class != 1 && (*(unsigned short *)(symbol_view + 16) || (*(unsigned char *)(symbol_view + 8) & 1) != 0 || symbol_class == 16 && second_pass) )
        goto check_debug_symbol_emission;
      is_global_record = 1;
      lib_fputs(global_record_directive, asm_output);
      if ( symbol_class == 16 )
        symbol_class = 8;
      break;
    case 114:
    case 116:
    case 118:
    case 120:
      put_type_record_reference(symbol);
      is_type_record = 1;
      lib_fputs(type_record_directive, asm_output);
      if ( symbol_class != 114 )
        break;
      if ( (*(unsigned char *)(symbol_view + 10) & 0x10) != 0 )
        goto enter_nested_object_mode;
      push_object_mode(0);
      ++scope_stack_base;
      break;
    default:
check_debug_symbol_emission:
      result = compiler_options.emit_debug_info;
      if ( !compiler_options.emit_debug_info && second_pass )
        return result;
      if ( !compiler_options.emit_debug_info && symbol_class != 112 && !*(unsigned short *)(symbol_view + 16) && (*(unsigned char *)(symbol_view + 8) & 1) != 0 )
        symbol_class = 8;
      lib_fputs(symbol_record_directive, asm_output);
      switch ( symbol_class )
      {
        case 115:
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
        case 16:
          if ( (*(unsigned char *)(symbol_view + 10) & 0x10) != 0 )
enter_nested_object_mode:
            push_object_mode(1);
          else
            push_object_mode(0);
          break;
        case 17:
          pop_object_mode();
          break;
      }
      break;
  }
  check_output_stream((int)asm_output);
  record_class = symbol_class;
  if ( symbol_class == 96 && object_mode && !scope_stack_base )
    record_class = 106;
  if ( symbol_class >= 8 && symbol_class <= 95 || symbol_class == 1 )
  {
    symbol_label_text = (char *)ccm_symbol_text(symbol);
    put_label(symbol_label_text);
    if ( (*(unsigned char *)(symbol_view + 10) & 4) != 0 )
      lib_fputs(plus_one_text, asm_output);
  }
  else if ( symbol_class == 114 )
  {
    if ( compiler_options.omit_formal_parameter_byte_count )
      put_signed_number(*(unsigned int *)(symbol_view + 4) & 1);
    else
      put_signed_number(*(unsigned int *)(symbol_view + 4) & 0x1FFFF);
  }
  else
  {
    symbol_value = *(unsigned int *)(symbol_view + 4);
    if ( object_mode && !compiler_options.use_fixed_frame_layout && record_class == 106 && symbol_value < 0 )
      symbol_value -= saved_register_bytes;
    put_signed_number(symbol_value);
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(44, asm_output);
  else
    *asm_output->_ptr++ = 44;
  storage_flags_word = symbol_debug_flags(symbol, symbol_class, is_global_record);
  put_number(record_class | (storage_flags_word << 16));
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(44, asm_output);
  else
    *asm_output->_ptr++ = 44;
  check_output_stream((int)asm_output);
  put_number(*(unsigned short *)(symbol_view + 18));
  decay_parameter_type(symbol);
  reset_object_record_encoding(&object_header);
  word_index = 0;
  encoded_name_length = 0;
  if ( (*(unsigned char *)(symbol_view + 8) & 0x40) == 0 )
    goto reset_unencoded_type_record;
  copy_words8((unsigned int *)&type_header, (unsigned int *)(symbol_view + 24));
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
        if ( encoded_name_length == -1 && symbol_class != 1 && compiler_options.dialect )
        {
          symbol_view = symbol;
          if ( symbol_class == 98 && header_is_function((SdsTypeHeader *)(symbol_view + 24)) && (*(unsigned char *)(symbol_view + 6) & 0x1C) != 0 )
          {
            warned_name = cxx_function_signature_text((SdsSymbol *)symbol);
            report_format_0x12(str_argument_types_too_long_for_func, warned_name);
          }
          else
          {
            warned_name = symbol_view + 48;
            report_format_0x12(str_argument_types_too_long_for_func, symbol_view + 48);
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
        if ( encoded_name_length == -1 && symbol_class != 1 && compiler_options.dialect )
        {
          class_name_text = (int)cxx_class_name_text((SdsSymbol *)member_descriptor);
          report_warning_with_two_texts(str_could_not_encode_class_name, class_name_text, symbol + 48);
        }
      }
      if ( member_descriptor )
      {
        if ( encoded_name_length != -1 )
        {
          encoded_name_length = encode_member_pointer(member_descriptor, &encoded_name_buffer, encoded_name_length, 256);
          if ( encoded_name_length == -1 && symbol_class != 1 )
            report_format_0x12(str_could_not_encode_member_pointer_f, symbol + 48);
        }
      }
    }
    if ( !add_type_derivation_word((int)&object_header, (int)encoded_words, derivation_kind, derivation_word) )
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
        if ( encoded_name_length == -1 && symbol_class != 1 && compiler_options.dialect )
        {
          aggregate_name_text = (int)cxx_class_name_text((SdsSymbol *)encoded_words[word_index + 64]);
          report_warning_with_two_texts(str_could_not_encode_class_name_3, aggregate_name_text, symbol + 48);
        }
      }
      if ( compiler_options.emit_debug_info && encoded_words[word_index + 64] )
        derivation_word = word_index++ | 0x80000000;
    }
  }
  if ( !add_type_base_word((int)&object_header, (int)encoded_words, type_header.kind_qualifiers, derivation_word)
    || encoded_name_length > 0 && !add_encoded_name_words(&object_header, (unsigned int *)encoded_words,
        (const unsigned char *)&encoded_name_buffer, encoded_name_length) )
  {
reset_unencoded_type_record:
    reset_object_record_encoding(&object_header);
  }
  if ( symbol_class == 16 )
  {
    copy_words8((unsigned int *)&type_header, (unsigned int *)(symbol + 24));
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
      saved_register_bytes = register_mask_cost(saved_registers_word, (*(unsigned int *)(symbol + 8) & 0x20000000u) >> 29);
      if ( (saved_registers_word & register_mask_flagged) != 0 )
        add_register_words(&object_header, (unsigned int *)encoded_words, 0, saved_registers_word | 0x20000000);
      else
        add_register_words(&object_header, (unsigned int *)encoded_words, 0, saved_registers_word);
    }
  }
  else if ( symbol_class == 81 )
  {
    if ( encoded_word_count(&object_header, (const unsigned int *)encoded_words) + 1 > 64 )
      ccm_template_error(str_toobj_no_opts);
    if ( *(unsigned int *)(symbol + 4) )
    {
      option_word_count = encoded_word_count(&object_header, (const unsigned int *)encoded_words);
      padding_words = option_word_count - object_header.word_count;
      while ( padding_words-- )
        encoded_words[object_header.word_count++] = 0;
      derivation_word = *(unsigned int *)(symbol + 4);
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
    lib_flsbuf(44, asm_output);
  else
    *asm_output->_ptr++ = 44;
  put_number(object_header.encoding_flags);
  for ( word_index = 0; object_header.word_count > word_index; ++word_index )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(44, asm_output);
    else
      *asm_output->_ptr++ = 44;
    if ( CCM1Q_HIGH_CHAR(encoded_words[word_index]) >= 0 )
    {
      if ( encoded_words[word_index] && ((unsigned int)encoded_words[word_index] & 0x8FFFFFFF) == 0 )
      {
        lib_fprintf(asm_output, str_28, ((unsigned int)encoded_words[word_index] >> 28) & 7);
        check_output_stream((int)asm_output);
      }
      else
      {
        put_number((signed int)encoded_words[word_index]);
      }
    }
    else if ( put_type_record_reference((int)encoded_words[((unsigned int)encoded_words[word_index] & 0xFFFFFFF) + 64]) )
    {
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(124, asm_output);
      else
        *asm_output->_ptr++ = 124;
      put_number(((((unsigned int)encoded_words[word_index] >> 28) & 7) << 28) | 0x80000000);
    }
  }
  if ( symbol_class == 17 && *(unsigned int *)(symbol + 12) )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(44, asm_output);
    else
      *asm_output->_ptr++ = 44;
    put_stmt_label(*(unsigned int *)(symbol + 12) + 1);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(45, asm_output);
    else
      *asm_output->_ptr++ = 45;
    if ( (*(unsigned char *)(symbol + 8) & 4) != 0 )
      put_stmt_label(*(unsigned int *)(symbol + 12));
    else
      put_internal_label(*(unsigned int *)(symbol + 12));
    check_output_stream((int)asm_output);
  }
  lib_fputs(record_comma_text, asm_output);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(34, asm_output);
  else
    *asm_output->_ptr++ = 34;
  symbol_view = symbol;
  if ( (*(unsigned char *)(symbol + 8) & 0x40) != 0 && (*(unsigned char *)(symbol_view + 48) || compiler_options.dialect && symbol_class == 98) )
  {
    if ( symbol_class >= 1 && symbol_class <= 15 || symbol_class == 16 || symbol_class == 100 )
    {
      put_label((char *)(symbol_view + 48));
    }
    else
    {
      if ( compiler_options.use_stdin_source_name && symbol_class == 112 )
      {
        lib_fputs(str_stdin, asm_output);
      }
      else if ( compiler_options.dialect
             && symbol_class == 98
             && header_is_function((SdsTypeHeader *)(symbol_view + 24))
             && (*(unsigned char *)(symbol_view + 6) & 0x1C) != 0 )
      {
        output_stream = asm_output;
        cxx_signature_text = (const char *)cxx_function_signature_text((SdsSymbol *)symbol);
        lib_fputs(cxx_signature_text, output_stream);
      }
      else
      {
        for ( name_cursor = (unsigned char *)(symbol_view + 48); ; ++name_cursor )
        {
          name_char = (char)*name_cursor;
          if ( !*name_cursor )
            break;
          if ( name_char == 34 || name_char == 92 )
          {
            if ( --asm_output->_cnt < 0 )
              lib_flsbuf(92, asm_output);
            else
              *asm_output->_ptr++ = 92;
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
  else if ( compiler_options.emit_debug_labels && !is_type_record && *(unsigned int *)(symbol_view + 12) )
  {
    if ( (*(unsigned char *)(symbol_view + 8) & 4) != 0 )
      put_stmt_label(*(unsigned int *)(symbol_view + 12));
    else
      put_internal_label(*(unsigned int *)(symbol_view + 12));
  }
  lib_fputs(quote_newline_text, asm_output);
  check_output_stream((int)asm_output);
  result = *(char *)(symbol_view + 20);
  if ( result == 16 )
  {
    result = symbol_view;
    if ( (*(unsigned char *)(symbol_view + 8) & 1) == 0 && !second_pass )
      return toobj(symbol, 1);
  }
  return result;
}
