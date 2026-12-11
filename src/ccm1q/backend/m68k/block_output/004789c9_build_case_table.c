/* 004789c9 build_case_table (READ: case blocks sorted (compare_case_values) and merged into the case set's output table with bounds and masks) */
#include "ccm1q_raw.h"
extern const void **__cdecl copy_block_list(_DWORD *, int, int) __asm__("FUN_00478d16");
extern int *__cdecl allocate_block128(int *a1) __asm__("FUN_004298f3");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern void __cdecl ccm1q_ref_004981a0(void *Base, size_t NumOfElements, size_t SizeOfElements, _CoreCrtNonSecureSearchSortCompareFunction CompareFunction) __asm__("FUN_004981a0");
extern int __cdecl compare_case_values(_DWORD *, _DWORD *) __asm__("FUN_00478dcb");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
int __cdecl build_case_table(int switch_record, int case_set) __asm__("FUN_004789c9");

int __cdecl build_case_table(int switch_record, int case_set)
{
  int width; // [esp+Ch] [ebp-5Ch]
  _DWORD *output_block; // [esp+14h] [ebp-54h]
  _DWORD work_list[10]; // [esp+18h] [ebp-50h] BYREF
  _DWORD *output_current; // [esp+40h] [ebp-28h]
  int width_mask; // [esp+44h] [ebp-24h]
  unsigned int least; // [esp+48h] [ebp-20h]
  unsigned int work_block; // [esp+4Ch] [ebp-1Ch] BYREF
  _DWORD *chosen; // [esp+50h] [ebp-18h]
  int signed_value; // [esp+54h] [ebp-14h]
  _DWORD *case_view; // [esp+58h] [ebp-10h]
  unsigned int sign_bit; // [esp+5Ch] [ebp-Ch]
  _DWORD *block; // [esp+60h] [ebp-8h]
  _DWORD *trimmed; // [esp+64h] [ebp-4h]

  copy_block_list(work_list, case_set, 0);
  case_view = (_DWORD *)case_set;
  work_list[2] = *(_DWORD *)(case_set + 16);
  work_list[3] = *(_DWORD *)(case_set + 12);
  work_list[5] = *(_DWORD *)(case_set + 28);
  work_list[6] = *(_DWORD *)(case_set + 24);
  work_list[4] = 0;
  work_list[7] = 0;
  work_list[8] = 0;
  width = *(char *)(case_set + 87);
  if ( width == 8 )
  {
    width_mask = 255;
    sign_bit = 128;
  }
  else if ( width == 16 )
  {
    width_mask = 0xFFFF;
    sign_bit = 0x8000;
  }
  else
  {
    width_mask = -1;
    sign_bit = 0x80000000;
  }
  qmemcpy((void *)(case_set + 44), work_list, 0x28u);
  allocate_block128((int *)&work_block);
  copy_block_list(work_list, case_set, 1);
  for ( block = (_DWORD *)work_list[0]; block; block = (_DWORD *)*block )
  {
    if ( (unsigned int)++poll_break_counter >= 0xA )
      poll_break();
    trimmed = block;
    ccm1q_ref_004981a0(block + 2, block[1], 8u, (_CoreCrtNonSecureSearchSortCompareFunction)compare_case_values);
  }
  output_current = *(_DWORD **)(case_set + 44);
  chosen = (_DWORD *)work_list[0];
  while ( chosen )
  {
    chosen = nullptr;
    least = *(_DWORD *)(case_set + 16);
    for ( block = (_DWORD *)work_list[0]; block; block = (_DWORD *)*block )
    {
      for ( trimmed = block; trimmed[1] && trimmed[2 * trimmed[1] + 1] == *(_DWORD *)(switch_record + 40); --trimmed[1] )
        ;
      if ( trimmed[1] && trimmed[2 * trimmed[1]] <= least )
      {
        least = trimmed[2 * trimmed[1]];
        chosen = block;
      }
    }
    if ( chosen )
    {
      if ( output_current[1] == 15 )
      {
        output_current = (_DWORD *)*output_current;
        output_current[1] = 0;
      }
      output_block = output_current;
      trimmed = chosen;
      output_current[2 * output_current[1] + 3] = chosen[2 * chosen[1] + 1];
      output_block[2 * output_block[1]++ + 2] = least;
      --trimmed[1];
      case_view = (_DWORD *)case_set;
      ++*(_DWORD *)(case_set + 60);
      if ( case_view[13] > least )
        case_view[13] = least;
      if ( case_view[14] < least )
        case_view[14] = least;
      signed_value = least & width_mask;
      if ( (sign_bit & least & width_mask) != 0 )
        signed_value |= ~width_mask;
      if ( (signed __int32)case_view[16] > (signed __int32)signed_value )
        case_view[16] = signed_value;
      if ( (signed __int32)case_view[17] < (signed __int32)signed_value )
        case_view[17] = signed_value;
      case_view[18] |= least;
      case_view[19] |= least - case_view[13];
    }
  }
  if ( output_current )
    *output_current = 0;
  return vfree((char *)ccm1q_ref_004a2b30, work_block);
}
