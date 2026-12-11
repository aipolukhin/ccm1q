/* 00454772 set_alignment_floor (READ: the alignment floor DAT_004bd594 the request, or the default DAT_004ae818 for none (begin_unit)) */
#include "ccm1q_raw.h"
extern int alignment_floor __asm__("DAT_004bd594");
extern int default_alignment_floor __asm__("DAT_004ae818");
void __cdecl set_alignment_floor(int requested_alignment) __asm__("FUN_00454772");

void __cdecl set_alignment_floor(int requested_alignment)
{
  alignment_floor = default_alignment_floor;
  if ( requested_alignment )
    alignment_floor = requested_alignment;
}
