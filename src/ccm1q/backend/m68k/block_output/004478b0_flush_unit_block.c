/* 004478b0 flush_unit_block (READ: outside a function (the current block DAT_004bd66c the unit block DAT_004bd670) the unit's pending blocks generated (genblk) and the generation begun again (init_generation), 1; else 0; pragma_region_name calls it) */
#include "ccm1q_raw.h"
extern int current_block __asm__("DAT_004bd66c");
extern SdsCompilerBlockCandidate *unit_block __asm__("DAT_004bd670");
extern int __cdecl genblk(SdsCompilerBlockCandidate *first_block) __asm__("FUN_004479d4");
extern int __cdecl init_generation(struct SdsCompilerBlockCandidate *a1) __asm__("FUN_0040acd1");
int flush_unit_block() __asm__("FUN_004478b0");

int flush_unit_block()
{
  if ( (SdsCompilerBlockCandidate *)current_block != unit_block )
    return 0;
  genblk(unit_block);
  init_generation(unit_block);
  return 1;
}
