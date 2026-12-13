#include "compiler_abi.h"
extern int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern unsigned int __cdecl ccm_release_register(int);
unsigned int __cdecl spill_temporary_register(SdsInstructionRule *rule);

unsigned int __cdecl spill_temporary_register(SdsInstructionRule *rule)
{
  tmpreg(rule, 0);
  return ccm_release_register(rule->opcode_dependent_aux);
}
