#include "compiler_abi.h"
#include "m68k_conditions.h"

int crunch(SdsExpression *, SdsInstructionRule *, int, int *, int, int *);
int ccm_raw_template_message(char *source);
extern char str_cannot_test_non_scalar_type[];
extern int condition_never_code;
int header_is_scalar(SdsTypeHeader *);

int test_condition(SdsExpression *node, int *jump_labels)
{
  if ( !header_is_scalar(&node->type_header) )
  {
    ccm_raw_template_message(str_cannot_test_non_scalar_type);
    return condition_never_code;
  }

  crunch(node, 0, 1, jump_labels, 0, 0);
  return node->value_or_left;
}
