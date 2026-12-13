#include "compiler_abi.h"
#include "instruction_rules.h"
extern SdsInstructionRule *register_rules[REGISTER_RULE_LIST_CAPACITY];
int __cdecl rule_register_supports(int wanted_register, char type_class);

int __cdecl rule_register_supports(int wanted_register, char type_class)
{
  SdsInstructionRule **rule;

  for ( rule = register_rules; *rule; ++rule )
  {
    if ( (wanted_register < 0 || (*rule)->opcode_dependent_aux == wanted_register) && ((*rule)->type_class_mask & (1 << type_class)) != 0 )
      return 1;
  }
  return 0;
}
