/* 00461c06 set_expression_use (READ: an expression's +0x14 set to the use) */
#include "ccm1q_raw.h"
void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");

void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use)
{
  if ( expression_or_null )
    expression_or_null->source_use_14 = (unsigned int)source_use;
}
