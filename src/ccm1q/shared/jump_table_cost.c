#include "compiler_abi.h"
extern int __cdecl choose_narrow_shift(int, unsigned int *, unsigned int *, unsigned char **, int, int *);
unsigned int __cdecl jump_table_cost(int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen);

unsigned int __cdecl jump_table_cost(int table, int operand, unsigned int *second_sum, unsigned int *first_sum, int *chosen)
{
  unsigned int result;
  unsigned char *row;

  *second_sum = 0;
  *first_sum = 0;
  choose_narrow_shift(operand, first_sum, second_sum, &row, 0, chosen);
  *second_sum += *((unsigned int *)row + 9) + *(unsigned int *)(table + 20) * *((unsigned int *)row + 5);
  result = (unsigned int)(*(unsigned int *)(table + 20) * *((unsigned int *)row + 6)) >> 1;
  *first_sum += result;
  return result;
}
