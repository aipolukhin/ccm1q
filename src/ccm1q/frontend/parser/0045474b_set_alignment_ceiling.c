/* 0045474b set_alignment_ceiling (READ: the alignment ceiling DAT_004bd60c the request, or the stack alignment DAT_004bc810 for none (#pragma maxalign)) */
#include "ccm1q_raw.h"
extern int alignment_ceiling __asm__("DAT_004bd60c");
extern int stack_alignment __asm__("DAT_004bc810");
void __cdecl set_alignment_ceiling(int requested_alignment) __asm__("FUN_0045474b");

void __cdecl set_alignment_ceiling(int requested_alignment)
{
  alignment_ceiling = stack_alignment;
  if ( requested_alignment )
    alignment_ceiling = requested_alignment;
}
