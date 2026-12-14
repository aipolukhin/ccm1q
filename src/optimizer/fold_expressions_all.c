#include "compiler_abi.h"
#include "flow_lists.h"

int fold_expressions(int *block_list, int fold_mode, unsigned int *changed, int allow_uses);
int fold_expressions_all(void *block_list, int fold_mode, unsigned int *changed_word)
{
  return fold_expressions(block_list, fold_mode, changed_word, 1);
}
