/* 0047a83f choose_offset_shift (READ: the shift of an offset pair (fixed by the larger shift, or the cheapest of five offset_pair_width costs), its costs added to the two sums) */
#include "ccm1q_raw.h"
extern _UNKNOWN shift_cost_rows __asm__("DAT_004a48e0");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern _DWORD __cdecl offset_pair_width(int, int, int, _DWORD) __asm__("FUN_0047ac59");
extern _DWORD __cdecl first_minimum_of_five(int, int, int, int, int) __asm__("FUN_0047ad04");
int __cdecl choose_offset_shift(int operand, _DWORD *first_sum, _DWORD *second_sum, int row, int second_pair, int fixed, _DWORD *chosen) __asm__("FUN_0047a83f");

int __cdecl choose_offset_shift(int operand, _DWORD *first_sum, _DWORD *second_sum, int row, int second_pair, int fixed, _DWORD *chosen)
{
  int upper_bound; // eax
  int pair_first; // [esp+10h] [ebp-28h]
  int base_second_width; // [esp+14h] [ebp-24h]
  int base_first_width; // [esp+18h] [ebp-20h]
  int first_width; // [esp+1Ch] [ebp-1Ch]
  int base_width; // [esp+20h] [ebp-18h]
  int plain_width; // [esp+24h] [ebp-14h]
  int pair_second; // [esp+28h] [ebp-10h]
  int pair_record; // [esp+2Ch] [ebp-Ch]

  pair_record = *(_DWORD *)(operand + 52) + 44;
  *(_DWORD *)row = (char *)&shift_cost_rows + 108 * (backend_type_size_bytes(*(SdsTypeHeaderCandidate **)(operand + 48)) / 2);
  *chosen = 0;
  chosen[1] = 0;
  if ( second_pair )
  {
    chosen[2] = *(_DWORD *)(pair_record + 20);
    upper_bound = *(_DWORD *)(pair_record + 24);
  }
  else
  {
    chosen[2] = *(_DWORD *)(pair_record + 8);
    upper_bound = *(_DWORD *)(pair_record + 12);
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
      chosen[3] >>= *((_BYTE *)chosen + 4);
      if ( !*chosen )
        chosen[2] >>= *((_BYTE *)chosen + 4);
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
        chosen[3] = *(_DWORD *)(pair_record + 12);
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
        chosen[3] = *(_DWORD *)(pair_record + 12);
        chosen[3] >>= *(_BYTE *)(pair_record + 36);
        break;
      case 4:
        *chosen = 0;
        chosen[1] = *(char *)(pair_record + 36);
        chosen[3] -= chosen[2];
        chosen[2] >>= *(_BYTE *)(pair_record + 36);
        chosen[3] >>= *(_BYTE *)(pair_record + 36);
        break;
      case 5:
        *chosen = 1;
        chosen[1] = *(char *)(pair_record + 37);
        chosen[3] -= chosen[2];
        chosen[3] >>= *(_BYTE *)(pair_record + 37);
        break;
      default:
        break;
    }
  }
  if ( chosen[1] )
  {
    if ( chosen[1] <= 8u || chosen[1] == 16 || chosen[1] >= 0x18u )
    {
      *second_sum += *(_DWORD *)(*(_DWORD *)row + 4);
      *first_sum += *(_DWORD *)(*(_DWORD *)row + 8);
    }
    else
    {
      *second_sum += *(_DWORD *)(*(_DWORD *)row + 12);
      *first_sum += *(_DWORD *)(*(_DWORD *)row + 16);
    }
  }
  if ( chosen[2] )
  {
    *second_sum += *(_DWORD *)(*(_DWORD *)row + 28);
    *first_sum += *(_DWORD *)(*(_DWORD *)row + 32);
  }
  *second_sum += *(_DWORD *)(*(_DWORD *)row + 20);
  *first_sum += *(_DWORD *)(*(_DWORD *)row + 24);
  return chosen[1];
}
