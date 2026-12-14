#include "compiler_abi.h"
#include "m68k_selection.h"
#include "options_file.h"
#include "m68k_conditions.h"

extern int condition_never_code;
int condition_code(SdsExpression *condition_node, int *jump_pair)
{
  if ( compiler_options.skip_expression_codegen )
    return condition_never_code;
  codegen_expression_root = condition_node;
  return test_condition(condition_node, jump_pair);
}
