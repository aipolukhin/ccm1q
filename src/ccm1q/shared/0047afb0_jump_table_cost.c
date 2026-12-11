/* 0047afb0 jump_table_cost (READ: a switch jump table's costs: choose_narrow_shift of the operand, then the row's per-entry costs times the table's count (the first halved)) */
#include "ccm1q_raw.h"
extern int __cdecl choose_narrow_shift(int a1, _DWORD *a2, _DWORD *a3, unsigned __int8 **a4, int a5, int *a6) __asm__("FUN_0047a2dd");
unsigned int __cdecl jump_table_cost(int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen) __asm__("FUN_0047afb0");

unsigned int __cdecl jump_table_cost(int table, int operand, _DWORD *second_sum, _DWORD *first_sum, int *chosen)
{
  unsigned int result; // eax
  unsigned __int8 *row; // [esp+Ch] [ebp-4h] BYREF

  *second_sum = 0;
  *first_sum = 0;
  choose_narrow_shift(operand, first_sum, second_sum, &row, 0, chosen);
  *second_sum += *((_DWORD *)row + 9) + *(_DWORD *)(table + 20) * *((_DWORD *)row + 5);
  result = (unsigned int)(*(_DWORD *)(table + 20) * *((_DWORD *)row + 6)) >> 1;
  *first_sum += result;
  return result;
}
