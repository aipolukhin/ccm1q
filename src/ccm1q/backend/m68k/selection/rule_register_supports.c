#include "compiler_abi.h"
extern int register_rules;
int __cdecl rule_register_supports(int wanted_register, char type_class);

int __cdecl rule_register_supports(int wanted_register, char type_class)
{
  int *rule;

  for ( rule = &register_rules; *rule; ++rule )
  {
    if ( (wanted_register < 0 || *(unsigned char *)(*rule + 6) == wanted_register) && (*(unsigned int *)*rule & (1 << type_class)) != 0 )
      return 1;
  }
  return 0;
}
