/* 0044da7c ccm_rule_list_accepts_register (READ: crunch spec) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strchr(const char *text, int character) __asm__("_strchr");
extern const char *type_selector_sets[] __asm__("PTR_DAT_004acff0");
BOOL __cdecl ccm_rule_list_accepts_register(int register_id, int *rule_list, int type_class_mask, int type_selector) __asm__("FUN_0044da7c");

BOOL __cdecl ccm_rule_list_accepts_register(int register_id, int *rule_list, int type_class_mask, int type_selector)
{
  const SdsRuleCandidate *rule;

  while ( (rule = (const SdsRuleCandidate *)*rule_list++) != nullptr )
  {
    if ( !(rule->type_class_mask & (unsigned int)type_class_mask) )
      continue;
    if ( type_selector && !lib_strchr(type_selector_sets[rule->type_subselector], type_selector) )
      continue;
    if ( rule->node_opcode == 10 && rule->opcode_dependent_aux == register_id )
      return 1;
    if ( rule->node_opcode == 40
      && ccm_rule_list_accepts_register(register_id, (int *)rule->left_rule_list, type_class_mask, type_selector) )
      return 1;
  }
  return 0;
}
