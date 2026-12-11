/* 0040dc5e. Build an integer-valued comparison and fold cases that can be decided while
 * preserving operand effects. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl arithmetic_conversion_code(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type) __asm__("FUN_00487c47");
extern int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");
extern char __cdecl narrow_comparison_type(_BYTE *, int, int, char) __asm__("FUN_00487ead");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern BOOL __cdecl header_is_bit_field(_BYTE *) __asm__("FUN_00485acf");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_variable_being_compared_to_ou[] __asm__("s_%s_variable_being_compared_to_ou_004b4ae0");
extern char str_unsigned_004a1d08[] __asm__("s_unsigned_004a1d08");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern SdsNodeCandidate *__cdecl ccm1q_construct_49_50(int a1, _BYTE *a2, _BYTE *a3) __asm__("FUN_0040d010");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8 a1, unsigned int a2, unsigned int a3, _DWORD *a4) __asm__("FUN_0040b6ba");
extern int __cdecl ccm_compare_fp(int, int) __asm__("FUN_0048fbc8");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern BOOL __cdecl nonzero(_DWORD *) __asm__("FUN_0048f850");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_comparing_pointer_to_integer[] __asm__("s_comparing_pointer_to_integer_004a1c70");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_types_for_compare[] __asm__("s_invalid_types_for_compare_004a1c50");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern char str_comparing_different_pointer_type[] __asm__("s_comparing_different_pointer_type_004a1d14");
extern int __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_compare_member_pointers(int comparison, SdsTypeHeaderCandidate *left_type, SdsNodeCandidate **left, SdsTypeHeaderCandidate *right_type, SdsNodeCandidate **right) __asm__("FUN_0042da68");
SdsNodeCandidate *__cdecl ccm1q_construct_86_91(int comparison_opcode, SdsNodeCandidate *left_operand, SdsNodeCandidate *right_operand) __asm__("FUN_0040dc5e");

SdsNodeCandidate *__cdecl ccm1q_construct_86_91(int comparison_opcode, SdsNodeCandidate *left_operand, SdsNodeCandidate *right_operand)
{
  BOOL right_constant_is_zero; // [esp+14h] [ebp-4Ch]
  SdsNodeCandidate *comma_swap_operand; // [esp+18h] [ebp-48h]
  SdsNodeCandidate *constant_swap_operand; // [esp+1Ch] [ebp-44h]
  SdsTypeHeaderCandidate right_type; // [esp+20h] [ebp-40h] BYREF
  int right_integer_kind; // [esp+28h] [ebp-38h]
  SdsTypeHeaderCandidate left_type; // [esp+2Ch] [ebp-34h] BYREF
  int left_integer_kind; // [esp+34h] [ebp-2Ch]
  SdsTypeHeaderCandidate *address_integer_type; // [esp+38h] [ebp-28h]
  SdsDerivationEntryCandidate *unsigned_right_value; // [esp+3Ch] [ebp-24h]
  SdsNodeCandidate *left_node; // [esp+40h] [ebp-20h]
  SdsDerivationEntryCandidate *right_value; // [esp+44h] [ebp-1Ch]
  unsigned int unsigned_left_value; // [esp+48h] [ebp-18h]
  SdsTypeHeaderCandidate common_type; // [esp+4Ch] [ebp-14h] BYREF
  BOOL folded_result; // [esp+54h] [ebp-Ch]
  int left_value; // [esp+58h] [ebp-8h]
  SdsTypeHeaderCandidate *right_header; // [esp+5Ch] [ebp-4h]

  left_operand = (SdsNodeCandidate *)decay_operand(left_operand);
  right_operand = (SdsNodeCandidate *)decay_operand(right_operand);
  left_node = left_operand;
  right_header = &right_operand->type_header;
  copy_words8(&left_type, left_operand);
  copy_words8(&right_type, right_header);
  common_type.kind_qualifiers = arithmetic_conversion_code(&left_type, &right_type);
  if ( common_type.kind_qualifiers )
  {
    common_type.derivation_count = 0;
    left_integer_kind = integer_kind_code(&left_type);
    if ( left_integer_kind )
    {
      right_integer_kind = integer_kind_code(&right_type);
      if ( right_integer_kind )
      {
        if ( left_node->opcode == 8 || LOBYTE(right_header[1].derivation_index) == 8 )
        {
          if ( left_node->opcode != 8
            || (left_node->flags_candidate & 8) != 0
            || LOBYTE(right_header[1].derivation_index) == 8 && (*(_WORD *)&right_header[1].kind_qualifiers & 8) == 0 )
          {
            if ( (left_node->opcode != 8 || (left_node->flags_candidate & 8) != 0)
              && LOBYTE(right_header[1].derivation_index) == 8
              && (*(_WORD *)&right_header[1].kind_qualifiers & 8) == 0 )
            {
              narrow_comparison_type(&common_type, (int)right_header[3].derivation_table, (right_integer_kind & 0x20) == 0, left_integer_kind);
            }
          }
          else
          {
            narrow_comparison_type(&common_type, left_node->value_or_left_1c, (left_integer_kind & 0x20) == 0, right_integer_kind);
          }
        }
        else if ( ((right_integer_kind & 0x20 ^ (unsigned __int8)left_integer_kind) & 0x20) != 0 )
        {
          if ( char_type_width < short_type_width && (left_integer_kind == 34 || right_integer_kind == 34) && (left_integer_kind == 2 || left_integer_kind == 3 || right_integer_kind == 2 || right_integer_kind == 3) )
            common_type.kind_qualifiers = 3;
        }
        else if ( ccm_type_widths[left_integer_kind & 0xF] <= ccm_type_widths[right_integer_kind & 0xF] )
        {
          common_type.kind_qualifiers = right_integer_kind;
        }
        else
        {
          common_type.kind_qualifiers = left_integer_kind;
        }
      }
    }
    if ( comparison_opcode != 86 && comparison_opcode != 87 )
      goto LABEL_51;
    if ( left_node->opcode == 8 && (left_node->flags_candidate & 8) == 0 )
    {
      constant_swap_operand = left_operand;
      left_operand = right_operand;
      right_operand = constant_swap_operand;
    }
    right_header = &right_operand->type_header;
    if ( right_operand->opcode == 8
      && (*(_WORD *)&right_header[1].kind_qualifiers & 8) == 0
      && header_is_bit_field(left_operand)
      && right_header[3].derivation_table == (SdsDerivationEntryCandidate *)1
      && backend_type_size_bytes(&left_operand->type_header) == 1 )
    {
      left_operand = (SdsNodeCandidate *)make_logical_not(left_operand);
      if ( comparison_opcode == 86 )
        return (SdsNodeCandidate *)make_logical_not(left_operand);
      return left_operand;
    }
    if ( LOBYTE(right_header[1].derivation_index) == 8
      && (*(_WORD *)&right_header[1].kind_qualifiers & 8) == 0
      && (!ccm_header_is_integer(right_header)
        ? (right_constant_is_zero = !nonzero(&right_header[3].derivation_table))
        : (right_constant_is_zero = right_header[3].derivation_table == nullptr),
          right_constant_is_zero) )
    {
      left_operand = (SdsNodeCandidate *)make_logical_not(left_operand);
      if ( comparison_opcode == 87 )
        return (SdsNodeCandidate *)make_logical_not(left_operand);
      return left_operand;
    }
    else
    {
LABEL_51:
      left_operand = backend_convert_expression_type(left_operand, &common_type);
      right_operand = backend_convert_expression_type(right_operand, &common_type);
      left_node = left_operand;
      right_header = &right_operand->type_header;
      if ( (common_type.kind_qualifiers & 0x20) != 0
        && (comparison_opcode == 89 && left_node->opcode == 8 && (left_node->flags_candidate & 8) == 0 && !left_node->value_or_left_1c
         || comparison_opcode == 88
         && LOBYTE(right_header[1].derivation_index) == 8
         && (*(_WORD *)&right_header[1].kind_qualifiers & 8) == 0
         && !right_header[3].derivation_table) )
      {
        report_format_0x12(str_variable_being_compared_to_ou, (int)str_unsigned_004a1d08);
        if ( comparison_opcode == 89 )
        {
          comma_swap_operand = left_operand;
          left_operand = right_operand;
          right_operand = comma_swap_operand;
        }
        copy_words8(right_operand, int_type_header);
        return ccm1q_construct_49_50(49, left_operand, right_operand);
      }
      else if ( left_node->opcode != 8
             || (left_node->flags_candidate & 8) != 0
             || LOBYTE(right_header[1].derivation_index) != 8
             || (*(_WORD *)&right_header[1].kind_qualifiers & 8) != 0 )
      {
        return make_node(comparison_opcode, (unsigned int)left_operand, (unsigned int)right_operand, int_type_header);
      }
      else
      {
        if ( ccm_header_is_integer(&common_type) )
        {
          left_value = left_node->value_or_left_1c;
          right_value = right_header[3].derivation_table;
        }
        else
        {
          left_value = ccm_compare_fp((int)&left_node->value_or_left_1c, (int)&right_header[3].derivation_table);
          right_value = nullptr;
        }
        folded_result = 0;
        if ( comparison_opcode == 86 || comparison_opcode == 87 )
        {
          if ( right_value == (SdsDerivationEntryCandidate *)left_value )
            folded_result = 1;
          if ( comparison_opcode == 87 )
            folded_result = !folded_result;
        }
        else if ( (common_type.kind_qualifiers & 0x20) != 0 )
        {
          unsigned_left_value = left_value;
          unsigned_right_value = right_value;
          switch ( comparison_opcode )
          {
            case 'X':
              folded_result = (unsigned int)unsigned_right_value > unsigned_left_value;
              break;
            case 'Y':
              folded_result = (unsigned int)unsigned_right_value < unsigned_left_value;
              break;
            case 'Z':
              folded_result = (unsigned int)unsigned_right_value >= unsigned_left_value;
              break;
            case '[':
              folded_result = (unsigned int)unsigned_right_value <= unsigned_left_value;
              break;
            default:
              break;
          }
        }
        else
        {
          switch ( comparison_opcode )
          {
            case 'X':
              folded_result = (int)right_value > left_value;
              break;
            case 'Y':
              folded_result = (int)right_value < left_value;
              break;
            case 'Z':
              folded_result = (int)right_value >= left_value;
              break;
            case '[':
              folded_result = (int)right_value <= left_value;
              break;
            default:
              break;
          }
        }
        left_node->value_or_left_1c = folded_result;
        copy_words8(left_node, int_type_header);
        return left_operand;
      }
    }
  }
  else if ( opt_50_dialect && cxx_compare_member_pointers(comparison_opcode, &left_type, &left_operand, &right_type, &right_operand) )
  {
    return left_operand;
  }
  else
  {
    common_type.kind_qualifiers = 0;
    common_type.derivation_count = 0;
    if ( header_is_pointer(&left_type) )
    {
      address_integer_type = integer_type_like(&left_type, 0);
      copy_words8(&common_type, &left_type);
      left_operand = convert_for_address(left_operand, address_integer_type);
    }
    else if ( ccm_header_is_integer(&left_type) )
    {
      if ( left_node->opcode != 8 || (left_node->flags_candidate & 8) != 0 || left_node->value_or_left_1c )
        report_message_0x12(str_comparing_pointer_to_integer);
    }
    else
    {
      ccm_raw_template_message(str_invalid_types_for_compare);
      left_operand = (SdsNodeCandidate *)make_int_constant(0);
    }
    if ( header_is_pointer(&right_type) )
    {
      address_integer_type = integer_type_like(&right_type, 0);
      if ( common_type.kind_qualifiers && !types_assignable(&common_type, &right_type, 4) )
      {
        if ( (left_node = left_operand, right_header = &right_operand->type_header, comparison_opcode != 86) && comparison_opcode != 87
          || (left_type.derivation_count != 1
           || (left_type.kind_qualifiers & 0xF) != 1
           || left_node->opcode != 8
           || (left_node->flags_candidate & 8) != 0
           || left_node->value_or_left_1c)
          && (right_type.derivation_count != 1
           || (right_type.kind_qualifiers & 0xF) != 1
           || LOBYTE(right_header[1].derivation_index) != 8
           || (*(_WORD *)&right_header[1].kind_qualifiers & 8) != 0
           || right_header[3].derivation_table) )
        {
          report_message_0x12(str_comparing_different_pointer_type);
        }
      }
      right_operand = convert_for_address(right_operand, address_integer_type);
    }
    else if ( ccm_header_is_integer(&right_type) )
    {
      right_header = &right_operand->type_header;
      if ( right_operand->opcode != 8 || (*(_WORD *)&right_header[1].kind_qualifiers & 8) != 0 || right_header[3].derivation_table )
        report_message_0x12(str_comparing_pointer_to_integer);
    }
    else
    {
      ccm_raw_template_message(str_invalid_types_for_compare);
      right_operand = (SdsNodeCandidate *)make_int_constant(0);
    }
    return (SdsNodeCandidate *)ccm1q_construct_86_91(comparison_opcode, (int)left_operand, (int)right_operand);
  }
}
