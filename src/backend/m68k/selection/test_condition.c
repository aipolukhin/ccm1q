#include "compiler_abi.h"

unsigned int crunch(int, unsigned int, int, int, unsigned int, unsigned int);
int ccm_raw_template_message(char *Source);
extern char str_cannot_test_non_scalar_type[];
extern int condition_never_code;
unsigned int header_is_scalar(int);
int test_condition(int node, int jump_pair)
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
