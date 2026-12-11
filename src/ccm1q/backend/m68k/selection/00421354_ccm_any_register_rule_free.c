/* 00421354 ccm_any_register_rule_free (READ: crunch spec) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int registers_taken __asm__("DAT_004bdc24");
int __cdecl ccm_any_register_rule_free(SdsRuleCandidate **records) __asm__("FUN_00421354");

int __cdecl ccm_any_register_rule_free(SdsRuleCandidate **records)
{
  while ( *records
       && (register_masks[(*records)->opcode_dependent_aux]
         & (ccm_busy_register_mask | registers_taken)) != 0 )
    ++records;
  return *records != nullptr;
}
