/* Typed C port of the frame input verified at 004446e5 and 00410d0c. */
#include "ccm1q_raw.h"

extern BOOL __cdecl bv_test_with_word_index(_DWORD *vector, unsigned int bit, int *chunk_word_index);
extern BOOL __cdecl bv_test(_DWORD *vector, unsigned int bit) __asm__("FUN_00410c9c");
extern int __cdecl block_tests_symbol(int block, int tested_owner, int definition, int caller_comparison_word) __asm__("FUN_00444608");

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");

/* O(1) time and space for the fixed two-chunk and branch fixtures. */
int test_main(int argc, const char **argv, const char **envp)
{
  _DWORD tail[] = {0, 3, 0, (unsigned int)-1, 0};
  _DWORD head[] = {(_DWORD)tail, 1, (unsigned int)-1};
  int word_index = -1;
  if ( !(bv_test_with_word_index(head, 64, &word_index) && word_index == 1) )
    return 1;
  if ( !(!bv_test_with_word_index(head, 32, &word_index) && word_index == 0) )
    return 2;
  if ( !(bv_test(head, 64) && !bv_test(head, 32)) )
    return 3;

  _DWORD condition_operand[4] = {0};
  _DWORD condition[8] = {0};
  _DWORD block[13] = {0};
  _DWORD assignment_operand[4] = {0};
  _DWORD assignment[9] = {0};
  _DWORD action[7] = {0};
  _DWORD definition[5] = {0};
  ((unsigned char *)block)[36] = 3;
  block[12] = (_DWORD)condition;
  ((unsigned char *)action)[21] = 1;
  action[6] = (_DWORD)assignment;
  definition[4] = (_DWORD)action;
  ((unsigned char *)assignment)[10] = 51;
  assignment[8] = (_DWORD)assignment_operand;
  assignment_operand[3] = 0x1234;

  ((unsigned char *)condition)[10] = 9;
  if ( !(block_tests_symbol((int)block, 0x4567, (int)definition, 0x1234) == 2) )
    return 4;
  if ( !(block_tests_symbol((int)block, 0x4567, (int)definition, 0x1235) == 0) )
    return 5;

  ((unsigned char *)condition)[10] = 18;
  condition[7] = (_DWORD)condition_operand;
  condition_operand[3] = 0x1235;
  if ( !(block_tests_symbol((int)block, 0x1235, (int)definition, 0x1234) == 1) )
    return 6;
  if ( !(block_tests_symbol((int)block, 0x4567, (int)definition, 0x1234) == 0) )
    return 7;
  return 0;
}
