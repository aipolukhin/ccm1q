/* 0040d7ed. Build multiplication after conversion and select a narrow or constant form when the
 * operands allow it. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl decay_operand(int) __asm__("FUN_004899a0");
extern _DWORD __cdecl arithmetic_conversion_code(int, int) __asm__("FUN_00487c47");
extern _DWORD __cdecl backend_convert_expression_type(int, _BYTE *) __asm__("FUN_00489c3c");
extern _DWORD __cdecl multiply_by_constant(int, int) __asm__("FUN_004105ea");
extern _DWORD __cdecl ccm_header_is_integer(_BYTE *) __asm__("FUN_00485a6d");
extern _UNKNOWN *mul_bytes_rules __asm__("PTR_DAT_004b3cc8");
extern _UNKNOWN *mul_words_rules __asm__("PTR_DAT_004b3d48");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern _DWORD __cdecl integer_kind_code(int) __asm__("FUN_00486ebb");
extern _DWORD __cdecl fits_kind(_DWORD, int, bool) __asm__("FUN_0048f683");
extern int integer_kind_list[5] __asm__("DAT_004a1ca8");
extern int __cdecl make_node(char a1, int a2, int a3, int a4) __asm__("FUN_0040b6ba");
extern int __cdecl make_binary_converted(int a1, int a2, int a3) __asm__("FUN_0040c8a4");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern char str_op_mul[] __asm__("DAT_004a1d04");
extern _DWORD __cdecl make_int_constant(_DWORD) __asm__("FUN_0045535c");
int __cdecl ccm1q_construct_74(int left_operand, int right_operand) __asm__("FUN_0040d7ed");

int __cdecl ccm1q_construct_74(int left_operand, int right_operand)
{
  int converted_right_constant; // eax
  int converted_left_constant; // eax
  int narrow_left; // eax
  int converted_left; // eax
  int narrow_right; // [esp-8h] [ebp-50h]
  int converted_left_variable; // [esp-4h] [ebp-4Ch]
  int converted_right_variable; // [esp-4h] [ebp-4Ch]
  int converted_right; // [esp-4h] [ebp-4Ch]
  int kind_index; // [esp+Ch] [ebp-3Ch]
  _BYTE half_type[8]; // [esp+10h] [ebp-38h] BYREF
  int right_kind; // [esp+18h] [ebp-30h]
  int right_width; // [esp+1Ch] [ebp-2Ch]
  int left_kind; // [esp+20h] [ebp-28h]
  int unsigned_bit; // [esp+24h] [ebp-24h]
  int left_width; // [esp+28h] [ebp-20h]
  int product_by_left_constant; // [esp+2Ch] [ebp-1Ch]
  int product_by_right_constant; // [esp+30h] [ebp-18h]
  int left_node; // [esp+34h] [ebp-14h]
  _BYTE common_type[8]; // [esp+38h] [ebp-10h] BYREF
  int half_width; // [esp+40h] [ebp-8h]
  int right_node; // [esp+44h] [ebp-4h]
  int decayed_left; // [esp+50h] [ebp+8h]
  int decayed_right; // [esp+54h] [ebp+Ch]

  decayed_left = decay_operand(left_operand);
  decayed_right = decay_operand(right_operand);
  right_node = decayed_right;
  left_node = decayed_left;
  common_type[0] = arithmetic_conversion_code(decayed_left, decayed_right);
  if ( common_type[0] )
  {
    common_type[1] = 0;
    if ( ccm_header_is_integer(common_type) )
    {
      if ( *(_BYTE *)(right_node + 10) != 8
        || (*(_WORD *)(right_node + 8) & 8) != 0
        || *(_BYTE *)(left_node + 10) == 8 && (*(_WORD *)(left_node + 8) & 8) == 0 )
      {
        if ( *(_BYTE *)(left_node + 10) == 8
          && (*(_WORD *)(left_node + 8) & 8) == 0
          && (*(_BYTE *)(right_node + 10) != 8 || (*(_WORD *)(right_node + 8) & 8) != 0) )
        {
          converted_right_variable = backend_convert_expression_type(decayed_right, common_type);
          converted_left_constant = backend_convert_expression_type(decayed_left, common_type);
          product_by_left_constant = multiply_by_constant(converted_left_constant, converted_right_variable);
          if ( product_by_left_constant )
            return product_by_left_constant;
        }
      }
      else
      {
        converted_left_variable = backend_convert_expression_type(decayed_left, common_type);
        converted_right_constant = backend_convert_expression_type(decayed_right, common_type);
        product_by_right_constant = multiply_by_constant(converted_right_constant, converted_left_variable);
        if ( product_by_right_constant )
          return product_by_right_constant;
      }
      left_node = decayed_left;
      right_node = decayed_right;
    }
    if ( !mul_bytes_rules || !mul_words_rules || *(_BYTE *)(left_node + 10) == 8 && *(_BYTE *)(right_node + 10) == 8 )
      goto LABEL_47;
    if ( !ccm_header_is_integer(common_type) )
      goto LABEL_47;
    half_width = ccm_type_widths[common_type[0] & 0xF];
    if ( half_width != 2 && half_width != 4 )
      goto LABEL_47;
    half_width >>= 1;
    left_kind = integer_kind_code(left_node);
    left_width = ccm_type_widths[left_kind & 0xF];
    right_kind = integer_kind_code(right_node);
    right_width = ccm_type_widths[right_kind & 0xF];
    if ( (((unsigned __int8)left_kind ^ (unsigned __int8)right_kind) & 0x20) != 0
      && (*(_BYTE *)(right_node + 10) != 8 || (*(_WORD *)(right_node + 8) & 8) != 0)
      && (*(_BYTE *)(left_node + 10) != 8 || (*(_WORD *)(left_node + 8) & 8) != 0) )
    {
      goto LABEL_47;
    }
    unsigned_bit = *(_BYTE *)(left_node + 10) != 8 || (*(_WORD *)(left_node + 8) & 8) != 0 ? left_kind & 0x20 : right_kind & 0x20;
    if ( half_width < left_width
      && (*(_BYTE *)(left_node + 10) != 8
       || (*(_WORD *)(left_node + 8) & 8) != 0
       || !fits_kind(*(_DWORD *)(left_node + 28), 8 * half_width, unsigned_bit == 0)) )
    {
      goto LABEL_47;
    }
    if ( right_width > half_width
      && (*(_BYTE *)(right_node + 10) != 8
       || (*(_WORD *)(right_node + 8) & 8) != 0
       || !fits_kind(*(_DWORD *)(right_node + 28), 8 * half_width, unsigned_bit == 0)) )
    {
      goto LABEL_47;
    }
    for ( kind_index = 0; integer_kind_list[kind_index] && ccm_type_widths[integer_kind_list[kind_index]] != half_width; ++kind_index )
      ;
    if ( integer_kind_list[kind_index] )
    {
      half_type[0] = unsigned_bit | integer_kind_list[kind_index];
      half_type[1] = 0;
      narrow_right = backend_convert_expression_type(decayed_right, half_type);
      narrow_left = backend_convert_expression_type(decayed_left, half_type);
      return make_node(77 - (half_width == 1), narrow_left, narrow_right, (int)common_type);
    }
    else
    {
LABEL_47:
      converted_right = backend_convert_expression_type(decayed_right, common_type);
      converted_left = backend_convert_expression_type(decayed_left, common_type);
      return make_binary_converted(74, converted_left, converted_right);
    }
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)str_op_mul);
    return make_int_constant(0);
  }
}
