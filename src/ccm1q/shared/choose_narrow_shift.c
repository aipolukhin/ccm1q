#include "compiler_abi.h"
#include "options_file.h"
extern char shift_cost_rows;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl narrow_shifted_width(unsigned int, unsigned int, int);
int __cdecl choose_narrow_shift(int operand, unsigned int *first_sum, unsigned int *second_sum, unsigned char **row, int second_record, int *chosen);

int __cdecl choose_narrow_shift(int operand, unsigned int *first_sum, unsigned int *second_sum, unsigned char **row, int second_record, int *chosen)
{
  unsigned int limit;
  int mask_record;
  char shifted_width;
  char unshifted_width;
  int owner;
  int record_shift;
  int chosen_shift;

  owner = *(unsigned int *)(operand + 52);
  if ( second_record )
    mask_record = owner + 44;
  else
    mask_record = owner + 4;
  *row = (unsigned char *)&shift_cost_rows
      + 108 * (backend_type_size_bytes(*(SdsTypeHeader **)(operand + 48)) / 2);
  if ( compiler_options.code_size_preference )
    limit = **row;
  else
    limit = (*row)[1];
  if ( *(unsigned int *)(mask_record + 16) < limit )
  {
    *chosen = 0;
    chosen[1] = 0;
    chosen[2] = 0;
  }
  else
  {
    record_shift = *(char *)(mask_record + 36);
    unshifted_width = narrow_shifted_width(*(unsigned int *)(mask_record + 28), *(char *)(owner + 86), 0);
    shifted_width = narrow_shifted_width(*(unsigned int *)(mask_record + 28), *(char *)(owner + 86), record_shift);
    if ( shifted_width >= unshifted_width || *(char *)(owner + 86) <= shifted_width )
    {
      if ( *(char *)(owner + 86) <= unshifted_width )
      {
        *chosen = 0;
        chosen[1] = 0;
        chosen[2] = 0;
      }
      else
      {
        *chosen = 0;
        if ( unshifted_width == 8 )
          chosen[1] = 256;
        else
          chosen[1] = 0x10000;
        if ( unshifted_width == 8 )
          chosen[2] = 1;
        else
          chosen[2] = 2;
      }
    }
    else
    {
      *chosen = record_shift;
      if ( shifted_width == 8 )
        chosen[1] = 256;
      else
        chosen[1] = 0x10000;
      if ( shifted_width == 8 )
        chosen[2] = 1;
      else
        chosen[2] = 2;
    }
  }
  chosen_shift = *chosen;
  if ( *chosen )
  {
    if ( chosen_shift <= 8 || chosen_shift == 16 || chosen_shift >= 24 )
    {
      *second_sum += *((unsigned int *)*row + 1);
      *first_sum += *((unsigned int *)*row + 2);
    }
    else
    {
      *second_sum += *((unsigned int *)*row + 3);
      *first_sum += *((unsigned int *)*row + 4);
    }
  }
  if ( chosen[1] )
  {
    *second_sum += *((unsigned int *)*row + 5);
    *first_sum += *((unsigned int *)*row + 6);
    *row = (unsigned char *)&shift_cost_rows + 108 * chosen[2] - 108;
  }
  return chosen_shift;
}
