#include "compiler_abi.h"
extern unsigned int __cdecl crunch(int, unsigned int, int, int, unsigned int, unsigned int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_test_non_scalar_type[];
extern int condition_never_code;
extern unsigned int __cdecl header_is_scalar(int);
int __cdecl test_condition(int node, int jump_pair);

int __cdecl test_condition(int node, int jump_pair)
{
  if ( header_is_scalar(node) )
  {
    crunch(node, 0, 1, jump_pair, 0, 0);
    return *(unsigned int *)(node + 28);
  }
  else
  {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return condition_never_code;
  }
}
