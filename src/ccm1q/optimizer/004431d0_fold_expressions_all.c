/* 004431d0 fold_expressions_all (READ: fold_expressions(a1, a2, a3, 1); phase "scrubbing expressions") */
#include "ccm1q_raw.h"
extern _DWORD __cdecl fold_expressions(int, int, int, int) __asm__("FUN_004431f6");
int __cdecl fold_expressions_all(int block_list, int fold_mode, int changed_word) __asm__("FUN_004431d0");

int __cdecl fold_expressions_all(int block_list, int fold_mode, int changed_word)
{
  return fold_expressions(block_list, fold_mode, changed_word, 1);
}
