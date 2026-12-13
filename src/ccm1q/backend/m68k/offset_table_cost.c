#include "compiler_abi.h"
extern unsigned int __cdecl choose_offset_shift(int, unsigned int *, unsigned int *, unsigned int **, bool, unsigned int, int);
extern int __cdecl fits_unsigned(int, int);
extern char shift_cost_rows;
extern int function_alignment;
unsigned int __cdecl offset_table_cost(unsigned int *table, int operand, unsigned int *second_sum, unsigned int *first_sum, int chosen);

unsigned int __cdecl offset_table_cost(unsigned int *table, int operand, unsigned int *second_sum, unsigned int *first_sum, int chosen)
{
  unsigned int result;
  int byte_padding;
  int offsets;
  unsigned int *row;
  unsigned int first_span;
  unsigned int second_span;
  int entry_size;
  unsigned int entries;
  unsigned int *table_view;

  *second_sum = 0;
  *first_sum = 0;
  table_view = table;
  entries = table[15];
  if ( entries )
  {
    first_span = table_view[14] - table_view[13];
    second_span = table_view[17] - table_view[16];
    choose_offset_shift(operand, first_sum, second_sum, &row, second_span < first_span, 0, chosen);
    offsets = *(unsigned int *)(chosen + 12);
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
    row = (unsigned int *)((char *)&shift_cost_rows + 108 * (entry_size / 2));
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
