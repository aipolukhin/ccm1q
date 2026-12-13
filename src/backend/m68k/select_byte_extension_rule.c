#include "compiler_abi.h"
extern char *byte_extension_rule_slot;
extern char ccm1q_ref_byte_extension_rule_supplementary_forms;
void select_byte_extension_rule();

void select_byte_extension_rule()
{
  byte_extension_rule_slot = &ccm1q_ref_byte_extension_rule_supplementary_forms;
}
