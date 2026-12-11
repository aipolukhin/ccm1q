/* 0042bee5 append_expression_sequence (READ: IDA. Appends a non-null expression to a possibly empty sequence using a comma node. Every path from the original EAX return discards it.) */
#include "ccm1q_raw.h"
extern int __cdecl ccm1q_construct_49_50(int, _BYTE *, _BYTE *) __asm__("FUN_0040d010");
void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression) __asm__("FUN_0042bee5");

void __cdecl append_expression_sequence(SdsNodeCandidate **sequence, SdsNodeCandidate *expression)
{
  if ( !expression )
    return;
  if ( *sequence )
    *sequence = (SdsNodeCandidate *)ccm1q_construct_49_50(49, (_BYTE *)*sequence, (_BYTE *)expression);
  else
    *sequence = expression;
}
