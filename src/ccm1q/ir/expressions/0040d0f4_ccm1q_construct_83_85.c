/* 0040d0f4. Build integer AND, XOR or OR after operand decay. Diagnose noninteger operands and
 * return zero. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern SdsNodeCandidate *__cdecl make_binary_converted(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c8a4");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_for[] __asm__("s_invalid_type_for_'%s'_004a1c20");
extern _UNKNOWN str_op_or __asm__("DAT_004a1cc4");
extern _UNKNOWN str_op_xor __asm__("DAT_004a1cc8");
extern _UNKNOWN str_op_and __asm__("DAT_004a1ccc");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
SdsNodeCandidate *__cdecl ccm1q_construct_83_85(int opcode, SdsTypeHeaderCandidate *left_operand, SdsTypeHeaderCandidate *right_operand) __asm__("FUN_0040d0f4");

SdsNodeCandidate *__cdecl ccm1q_construct_83_85(int opcode, SdsTypeHeaderCandidate *left_operand, SdsTypeHeaderCandidate *right_operand)
{
  SdsNodeCandidate *decayed_left; // [esp+1Ch] [ebp+Ch]
  SdsNodeCandidate *decayed_right; // [esp+20h] [ebp+10h]

  decayed_left = (SdsNodeCandidate *)decay_operand(left_operand);
  decayed_right = (SdsNodeCandidate *)decay_operand(right_operand);
  if ( ccm_header_is_integer(&decayed_left->type_header) && ccm_header_is_integer(&decayed_right->type_header) )
    return make_binary_converted(opcode, decayed_left, decayed_right);
  if ( opcode == 85 )
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_or);
  }
  else if ( opcode == 84 )
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_xor);
  }
  else
  {
    report_error_with_text(str_invalid_type_for, (int)&str_op_and);
  }
  return (SdsNodeCandidate *)make_int_constant(0);
}
