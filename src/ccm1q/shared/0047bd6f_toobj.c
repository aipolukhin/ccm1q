/* 0047bd6f toobj (BINARY_PREFIX: strings toobj - ...) */
/* IDA 0047bd6f. For the selected encoded-word variant, bit 3 at +0x08 participates in the decision to encode a
 * derivation reference. */
#include "ccm1q_raw.h"

extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char global_record_directive[] __asm__("DAT_004ae520");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl put_type_record_reference(int) __asm__("FUN_0047d09b");
extern char type_record_directive[] __asm__("DAT_004ae518");
extern char __cdecl push_object_mode(char) __asm__("FUN_0047d01d");
extern int scope_stack_base __asm__("DAT_004b9cc0");
extern char opt_32 __asm__("DAT_004be672");
extern char symbol_record_directive[] __asm__("DAT_004ae528");
extern void pop_object_mode() __asm__("FUN_0047d054");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern char object_mode __asm__("DAT_004b9cc4");
extern _BYTE *__cdecl ccm_symbol_text(int a1) __asm__("FUN_00454d09");
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
extern char plus_one_text[] __asm__("DAT_004ae530");
extern int __cdecl put_signed_number(signed int a1) __asm__("FUN_004546f6");
extern char opt_40 __asm__("DAT_004be680");
extern int saved_register_bytes __asm__("DAT_004b9918");
extern char opt_6f __asm__("DAT_004be6af");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern int __cdecl symbol_debug_flags(int, int, int) __asm__("FUN_0047d17c");
extern int __cdecl put_number(signed int a1) __asm__("FUN_004546b6");
extern int __cdecl decay_parameter_type(int) __asm__("FUN_0047d2e4");
extern SdsObjectRecordHeader *__cdecl clear_record_halfword_10(SdsObjectRecordHeader *) __asm__("FUN_00493f20");
extern int encoded_name_length __asm__("DAT_004b9cc8");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_toobj_no_barg[] __asm__("s_toobj_-_no_barg_004ae534");
extern int __cdecl encode_argument_types(SdsNominalRecordCandidate *a1, int a2, int a3, int a4, int a5) __asm__("FUN_004315de");
extern _UNKNOWN encoded_name_buffer __asm__("DAT_004b9968");
extern char *__cdecl cxx_function_signature_text(SdsNominalRecordCandidate *) __asm__("FUN_0047d34b");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_argument_types_too_long_for_func[] __asm__("s_argument_types_too_long_for_func_004ae544");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_linker_may_not_correctly_resolve[] __asm__("s_linker_may_not_correctly_resolve_004ae570");
extern char opt_50_dialect __asm__("DAT_004be690");
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char str_toobj_memptr[] __asm__("s_toobj_-_memptr_004ae5a8");
extern int member_pointer_index __asm__("DAT_004be88c");
extern int __cdecl encode_class_name(int a1, int a2, int a3, int a4) __asm__("FUN_00431af0");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern int __cdecl report_warning_with_two_texts(char *Format, int, int) __asm__("FUN_0048e330");
extern char str_could_not_encode_class_name_004ae5b8[] __asm__("s_could_not_encode_class_name_'%s'_004ae5b8");
extern int __cdecl encode_member_pointer(const SdsTypeDescriptorCandidate *, unsigned char *, int, int) __asm__("FUN_00431ccc");
extern char str_could_not_encode_member_pointer_f[] __asm__("s_could_not_encode_member_pointer_f_004ae5e4");
extern int __cdecl add_type_derivation_word(int, int, int, int) __asm__("FUN_00493f3b");
extern char str_could_not_encode_class_name_004ae610[] __asm__("s_could_not_encode_class_name_'%s'_004ae610");
extern int __cdecl add_type_base_word(int, int, __int16, int) __asm__("FUN_00494104");
extern int __cdecl add_encoded_name_words(SdsObjectRecordHeader *, unsigned int *, const unsigned char *, int) __asm__("FUN_004942bc");
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern int register_mask_flagged __asm__("DAT_004bcc20");
extern int __cdecl add_register_words(SdsObjectRecordHeader *header, unsigned int *words, unsigned int frame_word, unsigned int register_word) __asm__("FUN_00493d40");
extern int __cdecl register_mask_cost(int a1, int a2) __asm__("FUN_00420896");
extern char str_toobj_no_opts[] __asm__("s_toobj_-_no_opts_004ae63c");
extern int __cdecl encoded_word_count(const SdsObjectRecordHeader *, const unsigned int *) __asm__("FUN_004937a0");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char str_28[] __asm__("s_%d<<28_004ae64c");
extern int __cdecl put_stmt_label(unsigned int a1) __asm__("FUN_00454ca9");
extern int __cdecl put_internal_label(unsigned int a1) __asm__("FUN_00454c89");
extern char record_comma_text[] __asm__("DAT_004ae654");
extern char str_stdin[] __asm__("s_stdin_004ae658");
extern char opt_23 __asm__("DAT_004be663");
extern char opt_33 __asm__("DAT_004be673");
extern char quote_newline_text[] __asm__("DAT_004ae660");
int __cdecl toobj(int symbol, int second_pass) __asm__("FUN_0047bd6f");

int __cdecl toobj(int symbol, int second_pass)
{
  int result; // eax
  char *symbol_label_text; // eax
  int storage_flags_word; // eax
  signed int array_mode_word; // ebx
  SdsFunctionDescriptorCandidate *function_descriptor; // eax
  int class_name_text; // eax
  SdsTypeDescriptorCandidate *aggregate_descriptor; // eax
  int aggregate_name_text; // eax
  int frame_entry_index; // eax
  int registers_entry_index; // eax
  int frame_word_index; // eax
  int option_word_count; // eax
  const char *cxx_signature_text; // eax
  FILE *output_stream; // [esp-4h] [ebp-280h]
  int name_char; // [esp+18h] [ebp-264h]
  _BYTE *name_cursor; // [esp+1Ch] [ebp-260h]
  signed int register_offset; // [esp+20h] [ebp-25Ch]
  int padding_words; // [esp+24h] [ebp-258h]
  unsigned int registers_word; // [esp+28h] [ebp-254h]
  unsigned int saved_registers_word; // [esp+2Ch] [ebp-250h]
  int warned_name; // [esp+30h] [ebp-24Ch]
  signed int symbol_value; // [esp+34h] [ebp-248h]
  SdsTypeHeaderCandidate destination; // [esp+38h] [ebp-244h] BYREF
  SdsFunctionDescriptorCandidate *encoded_words[128]; // [esp+40h] [ebp-23Ch] BYREF
  int is_type_record; // [esp+240h] [ebp-3Ch]
  unsigned int derivation_word; // [esp+244h] [ebp-38h]
  int is_global_record; // [esp+248h] [ebp-34h]
  int word_index; // [esp+24Ch] [ebp-30h]
  int symbol_class; // [esp+250h] [ebp-2Ch]
  SdsTypeDescriptorCandidate *member_descriptor; // [esp+254h] [ebp-28h]
  SdsTypeHeaderCandidate type_header; // [esp+258h] [ebp-24h] BYREF
  SdsObjectRecordHeader object_header;
  int symbol_view; // [esp+270h] [ebp-Ch]
  int derivation_kind; // [esp+274h] [ebp-8h]
  int record_class; // [esp+278h] [ebp-4h]

  is_global_record = 0;
  symbol_view = symbol;
  is_type_record = 0;
  symbol_class = *(char *)(symbol + 20);
  switch ( symbol_class )
  {
    case 1:
    case 8:
    case 16:
      if ( symbol_class != 1 && (*(_WORD *)(symbol_view + 16) || (*(_BYTE *)(symbol_view + 8) & 1) != 0 || symbol_class == 16 && second_pass) )
        goto LABEL_15;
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
      if ( (*(_BYTE *)(symbol_view + 10) & 0x10) != 0 )
        goto LABEL_4;
      push_object_mode(0);
      ++scope_stack_base;
      break;
    default:
LABEL_15:
      result = opt_32;
      if ( !opt_32 && second_pass )
        return result;
      if ( !opt_32 && symbol_class != 112 && !*(_WORD *)(symbol_view + 16) && (*(_BYTE *)(symbol_view + 8) & 1) != 0 )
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
          if ( (*(_BYTE *)(symbol_view + 10) & 0x10) != 0 )
LABEL_4:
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
    if ( (*(_BYTE *)(symbol_view + 10) & 4) != 0 )
      lib_fputs(plus_one_text, asm_output);
  }
  else if ( symbol_class == 114 )
  {
    if ( opt_40 )
      put_signed_number(*(_DWORD *)(symbol_view + 4) & 1);
    else
      put_signed_number(*(_DWORD *)(symbol_view + 4) & 0x1FFFF);
  }
  else
  {
    symbol_value = *(_DWORD *)(symbol_view + 4);
    if ( object_mode && !opt_6f && record_class == 106 && symbol_value < 0 )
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
  put_number(*(unsigned __int16 *)(symbol_view + 18));
  decay_parameter_type(symbol);
  clear_record_halfword_10(&object_header);
  word_index = 0;
  encoded_name_length = 0;
  if ( (*(_BYTE *)(symbol_view + 8) & 0x40) == 0 )
    goto LABEL_125;
  copy_words8((_DWORD *)&type_header, (_DWORD *)(symbol_view + 24));
  if ( (type_header.kind_qualifiers & 0x10) != 0 && (type_header.kind_qualifiers & 0xF) == 2 )
    type_header.kind_qualifiers ^= 0xFu;
  type_header.kind_qualifiers &= ~0x10u;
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
      function_descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&type_header);
      encoded_words[word_index + 64] = function_descriptor;
      if ( !encoded_words[word_index + 64] )
        ccm_template_error(str_toobj_no_barg);
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_argument_types((SdsNominalRecordCandidate *)encoded_words[word_index + 64], (int)&encoded_name_buffer, encoded_name_length, 256, symbol_class);
        if ( encoded_name_length == -1 && symbol_class != 1 && opt_50_dialect )
        {
          symbol_view = symbol;
          if ( symbol_class == 98 && header_is_function((SdsTypeHeaderCandidate *)(symbol_view + 24)) && (*(_BYTE *)(symbol_view + 6) & 0x1C) != 0 )
          {
            warned_name = cxx_function_signature_text((SdsNominalRecordCandidate *)symbol);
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
      if ( is_global_record || !opt_32 )
      {
        if ( is_global_record )
        {
          derivation_word = descriptor_argument_count(encoded_words[word_index + 64]);
          if ( (encoded_words[word_index + 64]->flags_and_argument_count_04 & 2) != 0 && !derivation_word )
            derivation_word = 0x10000;
        }
      }
      else if ( (encoded_words[word_index + 64]->flags_and_argument_count_04 & 0x80000000) == 0 || (encoded_words[word_index + 64]->unknown_08[0] & 8) == 0 )
      {
        derivation_word = word_index++ | 0x80000000;
      }
    }
    else if ( (derivation_kind & 0x18) != 0 )
    {
      member_descriptor = nullptr;
      if ( (derivation_kind & 0x10) != 0 )
      {
        member_descriptor = struct_descriptor(&type_header);
        encoded_words[word_index + 64] = (SdsFunctionDescriptorCandidate *)member_descriptor;
        if ( !encoded_words[word_index + 64] )
          ccm_template_error(str_toobj_memptr);
        if ( opt_32 )
          derivation_word = word_index++ | 0x80000000;
      }
      member_pointer_index = derivation_word;
      derivation_word = derivation_kind;
      derivation_kind = 1;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((int)member_descriptor, (int)&encoded_name_buffer, encoded_name_length, 256);
        if ( encoded_name_length == -1 && symbol_class != 1 && opt_50_dialect )
        {
          class_name_text = (int)cxx_class_name_text((SdsNominalRecordCandidate *)member_descriptor);
          report_warning_with_two_texts(str_could_not_encode_class_name_004ae5b8, class_name_text, symbol + 48);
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
      goto LABEL_125;
    ccm_header_base_step(&type_header, &type_header);
  }
  derivation_word = 0;
  if ( (type_header.kind_qualifiers & 0xFu) >= 9 && (type_header.kind_qualifiers & 0xFu) <= 0xC )
  {
    if ( (type_header.kind_qualifiers & 0xF) == 0xB )
    {
      derivation_word = ccm_header_mode_word(&type_header);
    }
    else
    {
      aggregate_descriptor = struct_descriptor(&type_header);
      encoded_words[word_index + 64] = (SdsFunctionDescriptorCandidate *)aggregate_descriptor;
      if ( encoded_name_length != -1 )
      {
        encoded_name_length = encode_class_name((int)encoded_words[word_index + 64], (int)&encoded_name_buffer, encoded_name_length, 256);
        if ( encoded_name_length == -1 && symbol_class != 1 && opt_50_dialect )
        {
          aggregate_name_text = (int)cxx_class_name_text((SdsNominalRecordCandidate *)encoded_words[word_index + 64]);
          report_warning_with_two_texts(str_could_not_encode_class_name_004ae610, aggregate_name_text, symbol + 48);
        }
      }
      if ( opt_32 && encoded_words[word_index + 64] )
        derivation_word = word_index++ | 0x80000000;
    }
  }
  if ( !add_type_base_word((int)&object_header, (int)encoded_words, type_header.kind_qualifiers, derivation_word)
    || encoded_name_length > 0 && !add_encoded_name_words(&object_header, (unsigned int *)encoded_words,
        (const unsigned char *)&encoded_name_buffer, encoded_name_length) )
  {
LABEL_125:
    clear_record_halfword_10(&object_header);
  }
  if ( symbol_class == 16 )
  {
    copy_words8((_DWORD *)&type_header, (_DWORD *)(symbol + 24));
    if ( !object_mode || opt_6f )
    {
      registers_entry_index = derivation_entry_count(&type_header);
      registers_word = type_header.derivation_table[type_header.derivation_index + 1 + registers_entry_index].polymorphic_payload;
      if ( !opt_6f && (registers_word & register_mask_flagged) != 0 )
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
      saved_register_bytes = register_mask_cost(saved_registers_word, (*(_DWORD *)(symbol + 8) & 0x20000000u) >> 29);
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
    if ( *(_DWORD *)(symbol + 4) )
    {
      option_word_count = encoded_word_count(&object_header, (const unsigned int *)encoded_words);
      padding_words = option_word_count - object_header.word_count;
      while ( padding_words-- )
        encoded_words[object_header.word_count++] = nullptr;
      derivation_word = *(_DWORD *)(symbol + 4);
      if ( object_mode && !scope_stack_base && ((derivation_word >> 28) & 7) == 2 )
      {
        register_offset = derivation_word & 0xFFFFFFF | ((derivation_word & 0x8000000) == 0 ? 0 : 0xF0000000);
        if ( !opt_6f && register_offset < 0 )
          register_offset -= saved_register_bytes;
        derivation_word = register_offset & 0xFFFFFFF | 0x30000000;
      }
      encoded_words[object_header.word_count++] = (SdsFunctionDescriptorCandidate *)derivation_word;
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
    if ( SHIBYTE(encoded_words[word_index]) >= 0 )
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
  if ( symbol_class == 17 && *(_DWORD *)(symbol + 12) )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(44, asm_output);
    else
      *asm_output->_ptr++ = 44;
    put_stmt_label(*(_DWORD *)(symbol + 12) + 1);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(45, asm_output);
    else
      *asm_output->_ptr++ = 45;
    if ( (*(_BYTE *)(symbol + 8) & 4) != 0 )
      put_stmt_label(*(_DWORD *)(symbol + 12));
    else
      put_internal_label(*(_DWORD *)(symbol + 12));
    check_output_stream((int)asm_output);
  }
  lib_fputs(record_comma_text, asm_output);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(34, asm_output);
  else
    *asm_output->_ptr++ = 34;
  symbol_view = symbol;
  if ( (*(_BYTE *)(symbol + 8) & 0x40) != 0 && (*(_BYTE *)(symbol_view + 48) || opt_50_dialect && symbol_class == 98) )
  {
    if ( symbol_class >= 1 && symbol_class <= 15 || symbol_class == 16 || symbol_class == 100 )
    {
      put_label((char *)(symbol_view + 48));
    }
    else
    {
      if ( opt_23 && symbol_class == 112 )
      {
        lib_fputs(str_stdin, asm_output);
      }
      else if ( opt_50_dialect
             && symbol_class == 98
             && header_is_function((SdsTypeHeaderCandidate *)(symbol_view + 24))
             && (*(_BYTE *)(symbol_view + 6) & 0x1C) != 0 )
      {
        output_stream = asm_output;
        cxx_signature_text = (const char *)cxx_function_signature_text((SdsNominalRecordCandidate *)symbol);
        lib_fputs(cxx_signature_text, output_stream);
      }
      else
      {
        for ( name_cursor = (_BYTE *)(symbol_view + 48); ; ++name_cursor )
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
  else if ( opt_33 && !is_type_record && *(_DWORD *)(symbol_view + 12) )
  {
    if ( (*(_BYTE *)(symbol_view + 8) & 4) != 0 )
      put_stmt_label(*(_DWORD *)(symbol_view + 12));
    else
      put_internal_label(*(_DWORD *)(symbol_view + 12));
  }
  lib_fputs(quote_newline_text, asm_output);
  check_output_stream((int)asm_output);
  result = *(char *)(symbol_view + 20);
  if ( result == 16 )
  {
    result = symbol_view;
    if ( (*(_BYTE *)(symbol_view + 8) & 1) == 0 && !second_pass )
      return toobj(symbol, 1);
  }
  return result;
}
