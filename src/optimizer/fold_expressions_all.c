#include "compiler_abi.h"
extern unsigned int fold_expressions(int, int, int, int);
int fold_expressions_all(int block_list, int fold_mode, int changed_word)
{
  return fold_expressions(block_list, fold_mode, changed_word, 1);
}
