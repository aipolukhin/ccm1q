#include "compiler_abi.h"
extern char *transparent_value_rules_3;
extern char *transparent_long_value_rules_3;
void disable_pcrel_value_rules();

void disable_pcrel_value_rules()
{
  transparent_value_rules_3 = 0;
  transparent_long_value_rules_3 = 0;
}
