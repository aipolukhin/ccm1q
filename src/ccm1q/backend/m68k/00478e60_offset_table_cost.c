/* 00478e60 offset_table_cost (READ: a switch offset table's costs: choose_offset_shift (free), the entry size by the offsets' width, its row's costs over function_alignment (-1 past 0x4000 entries)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl choose_offset_shift(int, _DWORD *, _DWORD *, _DWORD **, bool, _DWORD, int) __asm__("FUN_0047a83f");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern _UNKNOWN shift_cost_rows __asm__("DAT_004a48e0");
extern int function_alignment __asm__("DAT_004bc7d0");
unsigned int __cdecl offset_table_cost(_DWORD *table, int operand, _DWORD *second_sum, _DWORD *first_sum, int chosen) __asm__("FUN_00478e60");

unsigned int __cdecl offset_table_cost(_DWORD *table, int operand, _DWORD *second_sum, _DWORD *first_sum, int chosen)
{
  unsigned int result; // eax
  BOOL byte_padding; // [esp+Ch] [ebp-20h]
  int offsets; // [esp+10h] [ebp-1Ch]
  _DWORD *row; // [esp+14h] [ebp-18h] BYREF
  unsigned int first_span; // [esp+18h] [ebp-14h]
  unsigned int second_span; // [esp+1Ch] [ebp-10h]
  int entry_size; // [esp+20h] [ebp-Ch]
  unsigned int entries; // [esp+24h] [ebp-8h]
  _DWORD *table_view; // [esp+28h] [ebp-4h]

  *second_sum = 0;
  *first_sum = 0;
  table_view = table;
  entries = table[15];
  if ( entries )
  {
    first_span = table_view[14] - table_view[13];
    second_span = table_view[17] - table_view[16];
    choose_offset_shift(operand, first_sum, second_sum, &row, second_span < first_span, 0, chosen);
    offsets = *(_DWORD *)(chosen + 12);
    if ( fits_unsigned(offsets, 8) )
    {
      entry_size = 1;
    }
    else if ( fits_unsigned(offsets, 16) )
    {
      entry_size = 2;
    }
    else
    {
      entry_size = 4;
    }
    row = (_DWORD *)((char *)&shift_cost_rows + 108 * (entry_size / 2));
    if ( entries >= 0x4000 || row[24] == 255 )
    {
      *second_sum = -1;
      *first_sum = -1;
      return (unsigned int)first_sum;
    }
    else
    {
      *first_sum += row[22] + (entries >> 1) * row[24];
      byte_padding = entry_size == 1 && function_alignment != 1;
      result = row[21] + entries * row[25] + entry_size * (entries + byte_padding) / function_alignment;
      *second_sum += result;
    }
  }
  else
  {
    *second_sum = 0;
    *first_sum = 0;
    return (unsigned int)first_sum;
  }
  return result;
}
