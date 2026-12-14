#include "compiler_abi.h"
#include "target_profile.h"

extern char *byte_extension_rule_slot;
extern char byte_extension_rule_supplementary_forms;
void select_byte_extension_rule(void)
{
  byte_extension_rule_slot = &byte_extension_rule_supplementary_forms;
}
