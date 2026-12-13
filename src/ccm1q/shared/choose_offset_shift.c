#include "compiler_abi.h"
extern char shift_cost_rows;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern unsigned int __cdecl offset_pair_width(int, int, int, unsigned int);
extern unsigned int __cdecl first_minimum_of_five(int, int, int, int, int);
int __cdecl choose_offset_shift(int operand, unsigned int *first_sum, unsigned int *second_sum, int row, int second_pair, int fixed, unsigned int *chosen);

int __cdecl choose_offset_shift(int operand, unsigned int *first_sum, unsigned int *second_sum, int row, int second_pair, int fixed, unsigned int *chosen)
{
  int upper_bound;
  int pair_first;
  int base_second_width;
  int base_first_width;
  int first_width;
  int base_width;
  int plain_width;
  int pair_second;
  int pair_record;

  pair_record = *(unsigned int *)(operand + 52) + 44;
  *(unsigned int *)row = (char *)&shift_cost_rows + 108 * (backend_type_size_bytes(*(SdsTypeHeader **)(operand + 48)) / 2);
  *chosen = 0;
  chosen[1] = 0;
  if ( second_pair )
  {
    chosen[2] = *(unsigned int *)(pair_record + 20);
    upper_bound = *(unsigned int *)(pair_record + 24);
  }
  else
  {
    chosen[2] = *(unsigned int *)(pair_record + 8);
    upper_bound = *(unsigned int *)(pair_record + 12);
  }
  chosen[3] = upper_bound;
  if ( fixed )
  {
    if ( *(char *)(pair_record + 36) < *(char *)(pair_record + 37) || second_pair && *(char *)(pair_record + 36) == *(char *)(pair_record + 37) && (int)chosen[2] < 0 )
    {
      *chosen = 1;
      chosen[1] = *(char *)(pair_record + 37);
    }
    else
    {
      *chosen = 0;
      chosen[1] = *(char *)(pair_record + 36);
    }
    chosen[3] -= chosen[2];
    if ( chosen[1] )
    {
      chosen[3] >>= *((unsigned char *)chosen + 4);
      if ( !*chosen )
        chosen[2] >>= *((unsigned char *)chosen + 4);
    }
  }
  else
  {
    pair_first = chosen[2];
    pair_second = chosen[3];
    plain_width = offset_pair_width(pair_first, pair_second, 0, 0);
    base_width = offset_pair_width(pair_first, pair_second, pair_first, 0);
    first_width = offset_pair_width(pair_first, pair_second, 0, *(char *)(pair_record + 36));
    base_first_width = offset_pair_width(pair_first, pair_second, pair_first, *(char *)(pair_record + 36));
    base_second_width = offset_pair_width(pair_first, pair_second, pair_first, *(char *)(pair_record + 37));
    switch ( first_minimum_of_five(plain_width, base_width, first_width, base_first_width, base_second_width) )
    {
      case 1:
        *chosen = 0;
        chosen[1] = 0;
        chosen[2] = 0;
        chosen[3] = *(unsigned int *)(pair_record + 12);
        break;
      case 2:
        *chosen = 0;
        chosen[1] = 0;
        chosen[3] -= chosen[2];
        break;
      case 3:
        *chosen = 0;
        chosen[1] = *(char *)(pair_record + 36);
        chosen[2] = 0;
        chosen[3] = *(unsigned int *)(pair_record + 12);
        chosen[3] >>= *(unsigned char *)(pair_record + 36);
        break;
      case 4:
        *chosen = 0;
        chosen[1] = *(char *)(pair_record + 36);
        chosen[3] -= chosen[2];
        chosen[2] >>= *(unsigned char *)(pair_record + 36);
        chosen[3] >>= *(unsigned char *)(pair_record + 36);
        break;
      case 5:
        *chosen = 1;
        chosen[1] = *(char *)(pair_record + 37);
        chosen[3] -= chosen[2];
        chosen[3] >>= *(unsigned char *)(pair_record + 37);
        break;
      default:
        break;
    }
  }
  if ( chosen[1] )
  {
    if ( chosen[1] <= 8u || chosen[1] == 16 || chosen[1] >= 0x18u )
    {
      *second_sum += *(unsigned int *)(*(unsigned int *)row + 4);
      *first_sum += *(unsigned int *)(*(unsigned int *)row + 8);
    }
    else
    {
      *second_sum += *(unsigned int *)(*(unsigned int *)row + 12);
      *first_sum += *(unsigned int *)(*(unsigned int *)row + 16);
    }
  }
  if ( chosen[2] )
  {
    *second_sum += *(unsigned int *)(*(unsigned int *)row + 28);
    *first_sum += *(unsigned int *)(*(unsigned int *)row + 32);
  }
  *second_sum += *(unsigned int *)(*(unsigned int *)row + 20);
  *first_sum += *(unsigned int *)(*(unsigned int *)row + 24);
  return chosen[1];
}
