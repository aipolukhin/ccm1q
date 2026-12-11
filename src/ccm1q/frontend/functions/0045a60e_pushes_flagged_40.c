/* 0045a60e pushes_flagged_40 (READ: over COMMA_VALUE (50) nodes the operands or-ed: a PUSH (33) with flag 0x40 at +8 true) */
#include "ccm1q_raw.h"
int __cdecl pushes_flagged_40(int expression_address) __asm__("FUN_0045a60e");

int __cdecl pushes_flagged_40(int expression_address)
{
  const SdsNodeCandidate *expression = (const SdsNodeCandidate *)expression_address;
  int right_flagged; // ebx

  if ( expression->opcode != 50 )
    return expression->opcode == 33 && (expression->flags_candidate & 0x40) != 0;
  right_flagged = pushes_flagged_40(expression->value_hi_or_right_20);
  return pushes_flagged_40(expression->value_or_left_1c) | right_flagged;
}
