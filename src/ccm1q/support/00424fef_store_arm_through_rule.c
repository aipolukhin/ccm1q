/* 00424fef BINARY: lower a conditional arm through a register assignment and then load it. */
#include "ccm1q_raw.h"

extern int __cdecl tmpreg(SdsRuleCandidate *rule, int allow_busy_special) __asm__("FUN_004213f1");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *source) __asm__("FUN_00455323");
extern void __cdecl backend_materialize_expression(SdsNodeCandidate *node, int mode) __asm__("FUN_0042101d");
extern SdsNodeCandidate *__cdecl make_address_of_function(int expression) __asm__("FUN_0048b150");
extern _DWORD __cdecl copy_words8(_DWORD *destination, const _DWORD *source) __asm__("FUN_004291da");
extern int __cdecl make_register_node(int register_id, _DWORD *type_words) __asm__("FUN_00455541");
extern int __cdecl make_node(char opcode, int left, int right, int type_header) __asm__("FUN_0040b6ba");
extern int __cdecl crunch(SdsNodeCandidate *node, SdsRuleCandidate *rule, int flags, int *context, int parent_opcode, int *parent_slot) __asm__("FUN_00421eaf");
extern int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int flags) __asm__("FUN_0044d0f0");
int __cdecl store_arm_through_rule(SdsRuleCandidate *rule, SdsNodeCandidate *arm) __asm__("FUN_00424fef");

int __cdecl store_arm_through_rule(SdsRuleCandidate *rule, SdsNodeCandidate *arm)
{
  unsigned int register_id = rule->opcode_dependent_aux;
  tmpreg(rule, 0);
  SdsNodeCandidate *value = backend_copy_expression_node(arm);
  if (value->opcode == 8)
    backend_materialize_expression(value, 0);
  value = make_address_of_function((int)value);

  _DWORD value_type[2];
  copy_words8(value_type, (const _DWORD *)&value->type_header);
  int destination = make_register_node(register_id, value_type);
  SdsNodeCandidate *assignment = (SdsNodeCandidate *)make_node(51, destination, (int)value, (int)value_type);

  arm->opcode = 19;
  arm->value_or_left_1c = (unsigned int)assignment;
  arm->flags_candidate = 0;
  crunch(assignment, nullptr, 16, nullptr, 19, nullptr);
  return load(rule, assignment, 0);
}
