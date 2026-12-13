#include "compiler_abi.h"
#include "m68k_conditions.h"

void ccm_spill_all_temporaries(void);
void clear_and_jump(int, int, char *Source);
int put_internal_label_line(unsigned int);
void jump_on_condition(int condition_node, int jump_label, char *annotation)
{
  int jump_condition;
  int condition_labels[2] = {jump_label, 0};

  ccm_spill_all_temporaries();
  jump_condition = test_condition((SdsExpression *)condition_node, condition_labels);
  clear_and_jump(jump_condition, jump_label, annotation);
  if ( condition_labels[1] )
    put_internal_label_line(condition_labels[1]);
}
