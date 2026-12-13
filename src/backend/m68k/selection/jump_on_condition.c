#include "compiler_abi.h"
extern void ccm_spill_all_temporaries();
extern SdsDerivationEntry *__cdecl test_condition(ccm1q_expression_view *, int *);
extern void __cdecl clear_and_jump(int, int, char *Source);
extern int __cdecl put_internal_label_line(unsigned int);
void __cdecl jump_on_condition(int condition_node, int jump_label, char *annotation);

void __cdecl jump_on_condition(int condition_node, int jump_label, char *annotation)
{
  SdsDerivationEntry *jump_condition;
  char condition_labels[8];

  *(unsigned int *)condition_labels = jump_label;
  *(unsigned int *)&condition_labels[4] = 0;
  ccm_spill_all_temporaries();
  jump_condition = test_condition((ccm1q_expression_view *)condition_node, (int *)condition_labels);
  clear_and_jump((int)jump_condition, jump_label, annotation);
  if ( *(unsigned int *)&condition_labels[4] )
    put_internal_label_line(*(unsigned int *)&condition_labels[4]);
}
