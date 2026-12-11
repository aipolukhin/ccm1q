/* 0040af4d new_item (READ: an item of a block and an action at the diagnostic position) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl allocate_item(_DWORD **) __asm__("FUN_0042996c");
extern int diagnostic_position __asm__("DAT_004bdcac");
_DWORD *__cdecl new_item(int owner_block, int owner_action) __asm__("FUN_0040af4d");

_DWORD *__cdecl new_item(int owner_block, int owner_action)
{
  _DWORD *item; // [esp+Ch] [ebp-8h]
  _DWORD *allocated_item; // [esp+10h] [ebp-4h] BYREF

  allocate_item(&allocated_item);
  item = allocated_item;
  allocated_item[6] = -1;
  item[3] = owner_block;
  item[4] = owner_action;
  *item = diagnostic_position;
  return allocated_item;
}
