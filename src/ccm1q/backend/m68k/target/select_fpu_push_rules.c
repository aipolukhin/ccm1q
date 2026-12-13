#include "compiler_abi.h"
extern int push_rules_27;
extern char fmove_s_push_rule;
extern int push_rules_28;
extern char fmove_d_push_rule;
void select_fpu_push_rules();

void select_fpu_push_rules()
{
  push_rules_27 = (int)&fmove_s_push_rule;
  push_rules_28 = (int)&fmove_d_push_rule;
}
