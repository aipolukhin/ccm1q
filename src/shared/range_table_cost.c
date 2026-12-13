#include "compiler_abi.h"
extern unsigned int __cdecl choose_offset_shift(int, unsigned int *, unsigned int *, unsigned int **, bool, int, int);
int __cdecl range_table_cost(unsigned int *table, int operand, unsigned int *second_sum, unsigned int *first_sum, int chosen);

int __cdecl range_table_cost(unsigned int *table, int operand, unsigned int *second_sum, unsigned int *first_sum, int chosen)
{
  unsigned int smaller_span;
  int result;
  unsigned int *row;
  unsigned int first_span;
  unsigned int second_span;
  unsigned int entries;
  unsigned int *table_view;
  int chosen_shift;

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
