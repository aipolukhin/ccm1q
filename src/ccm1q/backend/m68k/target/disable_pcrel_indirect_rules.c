#include "compiler_abi.h"
extern char *indirect_operand_rules_5;
extern char *indirect_operand_rules_b_5;
void disable_pcrel_indirect_rules();

void disable_pcrel_indirect_rules()
{
  indirect_operand_rules_5 = 0;
  indirect_operand_rules_b_5 = 0;
}
