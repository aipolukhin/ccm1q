#include "compiler_abi.h"
 



extern unsigned int __cdecl item_tree(int);
int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word);

int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word)
{
  int assignment_source_owner;
  int branch_expression;
  int definition_expression;
  int condition_owner = caller_comparison_word;

  if ( *(unsigned char *)(block + 36) == 3 )
  {
    branch_expression = *(unsigned int *)(block + 48);
    if ( *(unsigned char *)(branch_expression + 10) == 18 )
    {
      condition_owner = *(unsigned int *)(*(unsigned int *)(branch_expression + 28) + 12);
      if ( condition_owner == tested_owner )
        return 1;
    }
  }
  else
  {
    if ( *(unsigned char *)(block + 36) != 4 )
      return 0;
    condition_owner = *(unsigned int *)(*(unsigned int *)(block + 48) + 12);
    if ( condition_owner == tested_owner )
      return 1;
  }
  definition_expression = item_tree(definition);
  if ( *(unsigned char *)(definition_expression + 10) == 51 && (assignment_source_owner = *(unsigned int *)(*(unsigned int *)(definition_expression + 32) + 12)) != 0 && condition_owner == assignment_source_owner )
    return 2;
  else
    return 0;
}
