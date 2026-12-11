/* 0044a9cb initialize_struct (READ: a struct's initializer ('initstr'): its members in order (next_member_record, class 98), gaps padded (add_data_pad), bit fields packed into words (fold_to_width, add_data_int), other members laid out (layout_initializer_type), the tail padded to the size) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_initstr[] __asm__("s_initstr_004a7420");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int accept_left_brace() __asm__("FUN_0044a954");
extern void __cdecl initialize_scalar(SdsTypeHeaderCandidate *) __asm__("FUN_00449ec9");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern SdsCompilerActionCandidate *__cdecl add_data_int(unsigned int a1, unsigned int a2, unsigned int a3) __asm__("FUN_00409f57");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern _DWORD __cdecl add_data_pad(int, int) __asm__("FUN_0040a059");
extern char str_initstr_bckwrd[] __asm__("s_initstr_bckwrd_004a7340");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern SdsNodeCandidate *parse_initializer_element() __asm__("FUN_0044a58a");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_field_initializer_must_be_consta[] __asm__("s_field_initializer_must_be_consta_004a7428");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
extern _DWORD __cdecl describe_type_text(SdsTypeHeaderCandidate *) __asm__("FUN_00474ab0");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_unknown_dimension_of_array_in[] __asm__("s_unknown_dimension_of_array_in_%s_004a744c");
extern int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00449dc1");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int peek_token() __asm__("FUN_0041a8b7");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_initstr_field[] __asm__("s_initstr_field_004a7470");
extern void __cdecl close_initializer_braces(int a1) __asm__("FUN_0044a983");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern int initializer_symbol __asm__("DAT_004bd630");
void __cdecl initialize_struct(SdsTypeHeaderCandidate *struct_type) __asm__("FUN_0044a9cb");

void __cdecl initialize_struct(SdsTypeHeaderCandidate *struct_type)
{
  int type_text; // eax
  int member_bytes; // eax
  char member_taken; // [esp+10h] [ebp-54h]
  int braced; // [esp+14h] [ebp-50h]
  unsigned int field_bits; // [esp+18h] [ebp-4Ch]
  SdsTypeHeaderCandidate member_type; // [esp+1Ch] [ebp-48h] BYREF
  SdsNodeCandidate *node_mark; // [esp+24h] [ebp-40h] BYREF
  unsigned int pending_word_bytes; // [esp+28h] [ebp-3Ch]
  SdsTypeHeaderCandidate field_type; // [esp+2Ch] [ebp-38h] BYREF
  char aggregate_seen; // [esp+34h] [ebp-30h]
  signed int data_offset; // [esp+38h] [ebp-2Ch]
  SdsNodeCandidate *field_value; // [esp+3Ch] [ebp-28h]
  signed int mode_or_size; // [esp+40h] [ebp-24h]
  SdsNominalRecordCandidate *next_cursor; // [esp+44h] [ebp-20h] BYREF
  signed int aggregate_offset; // [esp+48h] [ebp-1Ch]
  SdsNodeCandidate *converted; // [esp+4Ch] [ebp-18h]
  unsigned int field_shift; // [esp+50h] [ebp-14h]
  SdsNominalRecordCandidate *member; // [esp+54h] [ebp-10h]
  SdsNominalRecordCandidate *cursor; // [esp+58h] [ebp-Ch] BYREF
  unsigned int field_width; // [esp+5Ch] [ebp-8h]
  unsigned int pending_word; // [esp+60h] [ebp-4h]

  data_offset = 0;
  pending_word = 0;
  pending_word_bytes = 0;
  if ( type_base_code(struct_type) != 10 )
    ccm_template_error(str_initstr);
  braced = accept_left_brace();
  if ( opt_50_dialect && !braced && types_assignable(struct_type, (_DWORD *)(initializer_symbol + 24), 1) )
  {
    initialize_scalar(struct_type);
  }
  else
  {
    aggregate_seen = 0;
    cursor = (SdsNominalRecordCandidate *)complete_struct_descriptor(struct_type);
    while ( (*next_member_record(&cursor, &cursor))->record_class_14 == 98 )
    {
      member_taken = 0;
      member = cursor;
      if ( !opt_50_dialect
        || (member->flags_08 & 0x2000000) == 0
        && !header_is_function(&member->type_header_18)
        && (!aggregate_seen || pending_word_bytes || *(_DWORD *)&member->flags_04 != aggregate_offset) )
      {
        while ( (signed __int32)*(_DWORD *)&member->flags_04 > (signed __int32)data_offset )
        {
          if ( pending_word_bytes )
          {
            add_data_int(initializer_space_kind, pending_word, pending_word_bytes);
            data_offset += pending_word_bytes;
            pending_word_bytes = 0;
          }
          else
          {
            add_data_pad(initializer_space_kind, *(_DWORD *)&member->flags_04 - data_offset);
            data_offset = *(_DWORD *)&member->flags_04;
          }
        }
        if ( *(_DWORD *)&member->flags_04 != data_offset )
          ccm_template_error(str_initstr_bckwrd);
        copy_words8(&member_type, &cursor->type_header_18.kind_qualifiers);
        if ( header_is_bit_field(&member_type) )
        {
          field_type.kind_qualifiers = bit_field_kind_code(&member_type);
          field_type.derivation_count = 0;
          field_width = ccm_type_widths[field_type.kind_qualifiers & 0xF];
          if ( !pending_word_bytes )
            pending_word = 0;
          pending_word_bytes = field_width;
          member_taken = 1;
          node_allocate(&node_mark);
          field_value = parse_initializer_element();
          if ( field_value->opcode != 8 || (field_value->flags_candidate & 8) != 0 )
          {
            ccm_raw_template_message(str_field_initializer_must_be_consta);
            field_value = (SdsNodeCandidate *)make_int_constant(0);
          }
          field_value = backend_convert_expression_type(field_value, &field_type);
          converted = field_value;
          mode_or_size = ccm_header_mode_word(&member_type);
          field_bits = fold_to_width(converted->value_or_left_1c, BYTE1(mode_or_size), 0);
          field_shift = 8 * pending_word_bytes - BYTE2(mode_or_size) - BYTE1(mode_or_size);
          pending_word |= field_bits << (8 * pending_word_bytes - BYTE2(mode_or_size) - BYTE1(mode_or_size));
          vfree((char *)node_pool, (unsigned int)node_mark);
        }
        else if ( cursor->name_prefix_30[0] )
        {
          member_taken = 1;
          if ( layout_initializer_type(&member_type) )
          {
            type_text = describe_type_text(struct_type);
            report_error_with_text(str_unknown_dimension_of_array_in, type_text);
          }
          aggregate_seen = 1;
          aggregate_offset = data_offset;
          member_bytes = backend_type_size_bytes(&member_type);
          data_offset += member_bytes;
        }
        if ( (struct_type->kind_qualifiers & 0xF) == 0xC || (*next_member_record(&next_cursor, &cursor))->record_class_14 != 98 )
          break;
        if ( member_taken && peek_token() != 40 )
          expect_token(44);
      }
    }
    next_cursor = (SdsNominalRecordCandidate *)complete_struct_descriptor(struct_type);
    mode_or_size = *(_DWORD *)&next_cursor->flags_04;
    while ( mode_or_size > data_offset )
    {
      if ( pending_word_bytes )
      {
        add_data_int(initializer_space_kind, pending_word, pending_word_bytes);
        data_offset += pending_word_bytes;
        pending_word_bytes = 0;
      }
      else
      {
        add_data_pad(initializer_space_kind, mode_or_size - data_offset);
        data_offset = mode_or_size;
      }
    }
    if ( mode_or_size != data_offset )
      ccm_template_error(str_initstr_bckwrd);
    if ( pending_word_bytes )
      ccm_template_error(str_initstr_field);
    close_initializer_braces(braced);
  }
}
