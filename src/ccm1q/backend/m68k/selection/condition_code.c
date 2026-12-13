#include "compiler_abi.h"
#include "options_file.h"
extern int condition_never_code;
extern SdsTypeHeader *codegen_expression_root;
extern int __cdecl test_condition(int, int);
int __cdecl condition_code(SdsTypeHeader *condition_node, int jump_pair);

int __cdecl condition_code(SdsTypeHeader *condition_node, int jump_pair)
{
  if ( compiler_options.skip_expression_codegen )
    return condition_never_code;
  codegen_expression_root = condition_node;
  return test_condition((int)condition_node, jump_pair);
}
