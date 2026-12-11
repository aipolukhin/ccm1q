/* 004213c7 spill_temporary_register (READ: tmpreg(rule, 0) (reserve or materialize the busy value), then ccm_release_register of the rule's register byte (+6); crunch calls it for rule records, t_gsdirect for its D1 and A0 scratch rules. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");
extern unsigned int __cdecl ccm_release_register(int) __asm__("FUN_00421000");
unsigned int __cdecl spill_temporary_register(SdsRuleCandidate *rule) __asm__("FUN_004213c7");

unsigned int __cdecl spill_temporary_register(SdsRuleCandidate *rule)
{
  tmpreg(rule, 0);
  return ccm_release_register(rule->opcode_dependent_aux);
}
