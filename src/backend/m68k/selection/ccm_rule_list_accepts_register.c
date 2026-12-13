#include "compiler_abi.h"
#include "instruction_rules.h"
extern char *__cdecl lib_strchr(const char *text, int character);
int __cdecl ccm_rule_list_accepts_register(int register_id, SdsInstructionRule *const *rule_list, int type_class_mask, int type_selector);

int __cdecl ccm_rule_list_accepts_register(int register_id, SdsInstructionRule *const *rule_list, int type_class_mask, int type_selector)
{
  const SdsInstructionRule *rule;

  while ( (rule = *rule_list++) != 0 )
  {
    if ( !(rule->type_class_mask & (unsigned int)type_class_mask) )
      continue;
    if ( type_selector && !lib_strchr(type_selector_sets[rule->size_set], type_selector) )
      continue;
    if ( rule->node_opcode == EXPR_REGISTER && rule->opcode_dependent_aux == register_id )
      return 1;
    if ( rule->node_opcode == SDS_RULE_DELEGATE
      && ccm_rule_list_accepts_register(register_id, rule->left_rule_list, type_class_mask, type_selector) )
      return 1;
  }
  return 0;
}
