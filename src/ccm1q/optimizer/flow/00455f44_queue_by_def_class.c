/* 00455f44 queue_by_def_class (READ: a record queued by uses_def_class: 1 on DAT_004b8698, 2 on DAT_004b86b8 (value 1), 3 none; the class at +0x48) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl uses_def_class(int, _DWORD) __asm__("FUN_00455ff1");
extern int __cdecl append_block_list(_DWORD *a1, int a2) __asm__("FUN_00455e5a");
extern int ccm1q_ref_004b8698 __asm__("DAT_004b8698");
extern int ccm1q_ref_004b86b8 __asm__("DAT_004b86b8");
int __cdecl queue_by_def_class(int def_record) __asm__("FUN_00455f44");

int __cdecl queue_by_def_class(int def_record)
{
  int def_class; // [esp+Ch] [ebp-8h]
  int queued; // [esp+10h] [ebp-4h]

  queued = 0;
  def_class = uses_def_class(def_record, *(_DWORD *)(def_record + 28));
  switch ( def_class )
  {
    case 1:
      append_block_list(&ccm1q_ref_004b8698, def_record);
      *(_BYTE *)(def_record + 72) = 1;
      break;
    case 2:
      append_block_list(&ccm1q_ref_004b86b8, def_record);
      *(_BYTE *)(def_record + 72) = 2;
      return 1;
    case 3:
      *(_BYTE *)(def_record + 72) = 3;
      break;
  }
  return queued;
}
