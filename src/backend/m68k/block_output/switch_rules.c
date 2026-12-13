#include "compiler_abi.h"
extern char register_rule_d0_override;
SdsInstructionRule *__cdecl switch_rules(int selector_class);

SdsInstructionRule *__cdecl switch_rules(int selector_class)
{
  (void)selector_class;
  return (SdsInstructionRule *)&register_rule_d0_override;
}
