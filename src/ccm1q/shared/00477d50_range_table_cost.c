/* 00477d50 range_table_cost (READ: a switch range table's costs: choose_offset_shift (fixed), the smaller span shifted plus one entries (0x4000 or more: -1)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl choose_offset_shift(int, _DWORD *, _DWORD *, _DWORD **, bool, int, int) __asm__("FUN_0047a83f");
int __cdecl range_table_cost(_DWORD *table, int operand, _DWORD *second_sum, _DWORD *first_sum, int chosen) __asm__("FUN_00477d50");

int __cdecl range_table_cost(_DWORD *table, int operand, _DWORD *second_sum, _DWORD *first_sum, int chosen)
{
  unsigned int smaller_span; // eax
  int result; // eax
  _DWORD *row; // [esp+Ch] [ebp-18h] BYREF
  unsigned int first_span; // [esp+10h] [ebp-14h]
  unsigned int second_span; // [esp+14h] [ebp-10h]
  unsigned int entries; // [esp+18h] [ebp-Ch]
  _DWORD *table_view; // [esp+1Ch] [ebp-8h]
  int chosen_shift; // [esp+20h] [ebp-4h]

  *second_sum = 0;
  *first_sum = 0;
  table_view = table;
  entries = table[15];
  if ( entries )
  {
    first_span = table_view[14] - table_view[13];
    second_span = table_view[17] - table_view[16];
    chosen_shift = choose_offset_shift(operand, first_sum, second_sum, &row, second_span < first_span, 1, chosen);
    first_span >>= chosen_shift;
    second_span >>= chosen_shift;
    smaller_span = second_span;
    if ( second_span >= first_span )
      smaller_span = first_span;
    entries = smaller_span + 1;
    if ( smaller_span + 1 < 0x4000 )
    {
      *first_sum += row[12];
      result = row[11] + entries * row[13];
      *second_sum += result;
    }
    else
    {
      *second_sum = -1;
      *first_sum = -1;
      return (int)first_sum;
    }
  }
  else
  {
    *second_sum = 0;
    *first_sum = 0;
    return (int)first_sum;
  }
  return result;
}
