#include "compiler_abi.h"
#include "register_reuse.h"
#include "m68k_selection.h"

int tmpreg(SdsInstructionRule *record, int allow_busy_special);
void spill_temporary_register(SdsInstructionRule *rule)
{
  tmpreg(rule, 0);
  ccm_release_register(rule->opcode_dependent_aux);
}
