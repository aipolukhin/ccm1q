#include "compiler_abi.h"
extern int tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern unsigned int ccm_release_register(int);
unsigned int spill_temporary_register(SdsInstructionRule *rule)
{
  tmpreg(rule, 0);
  return ccm_release_register(rule->opcode_dependent_aux);
}
