/* 0047a2dd choose_narrow_shift (READ: the shift and narrowed width of an operand's mask record by narrow_shifted_width and the cost row of its size, their costs added to the two sums) */
#include "ccm1q_raw.h"
extern _UNKNOWN shift_cost_rows __asm__("DAT_004a48e0");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern char opt_25 __asm__("DAT_004be665");
extern _DWORD __cdecl narrow_shifted_width(_DWORD, _DWORD, int) __asm__("FUN_0047a59b");
int __cdecl choose_narrow_shift(int operand, _DWORD *first_sum, _DWORD *second_sum, unsigned __int8 **row, int second_record, int *chosen) __asm__("FUN_0047a2dd");

int __cdecl choose_narrow_shift(int operand, _DWORD *first_sum, _DWORD *second_sum, unsigned __int8 **row, int second_record, int *chosen)
{
  unsigned int limit; // [esp+Ch] [ebp-1Ch]
  int mask_record; // [esp+10h] [ebp-18h]
  char shifted_width; // [esp+14h] [ebp-14h]
  char unshifted_width; // [esp+18h] [ebp-10h]
  int owner; // [esp+20h] [ebp-8h]
  int record_shift; // [esp+24h] [ebp-4h]
  int chosen_shift; // [esp+24h] [ebp-4h]

  owner = *(_DWORD *)(operand + 52);
  if ( second_record )
    mask_record = owner + 44;
  else
    mask_record = owner + 4;
  *row = (unsigned __int8 *)&shift_cost_rows
      + 108 * (backend_type_size_bytes(*(SdsTypeHeaderCandidate **)(operand + 48)) / 2);
  if ( opt_25 )
    limit = **row;
  else
    limit = (*row)[1];
  if ( *(_DWORD *)(mask_record + 16) < limit )
  {
    *chosen = 0;
    chosen[1] = 0;
    chosen[2] = 0;
  }
  else
  {
    record_shift = *(char *)(mask_record + 36);
    unshifted_width = narrow_shifted_width(*(_DWORD *)(mask_record + 28), *(char *)(owner + 86), 0);
    shifted_width = narrow_shifted_width(*(_DWORD *)(mask_record + 28), *(char *)(owner + 86), record_shift);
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
      *second_sum += *((_DWORD *)*row + 1);
      *first_sum += *((_DWORD *)*row + 2);
    }
    else
    {
      *second_sum += *((_DWORD *)*row + 3);
      *first_sum += *((_DWORD *)*row + 4);
    }
  }
  if ( chosen[1] )
  {
    *second_sum += *((_DWORD *)*row + 5);
    *first_sum += *((_DWORD *)*row + 6);
    *row = (unsigned __int8 *)&shift_cost_rows + 108 * chosen[2] - 108;
  }
  return chosen_shift;
}
