#include "compiler_abi.h"
#include "options_file.h"
#include "m68k_conditions.h"

extern int condition_never_code;
extern SdsTypeHeader *codegen_expression_root;
int condition_code(SdsTypeHeader *condition_node, int jump_pair)
{
  if ( compiler_options.skip_expression_codegen )
    return condition_never_code;
  codegen_expression_root = condition_node;
  return test_condition((SdsExpression *)condition_node, (int *)jump_pair);
}
