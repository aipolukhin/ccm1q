#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
extern int registers_taken;
int __cdecl ccm_any_register_rule_free(SdsInstructionRule **records);

int __cdecl ccm_any_register_rule_free(SdsInstructionRule **records)
{
  while ( *records
       && (register_masks[(*records)->opcode_dependent_aux]
         & (ccm_busy_register_mask | registers_taken)) != 0 )
    ++records;
  return *records != 0;
}
