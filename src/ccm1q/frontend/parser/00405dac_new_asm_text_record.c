/* 00405dac new_asm_text_record (READ: a 68-byte record of the pool DAT_004a2b38: +0 none, +4 0, +5 the kind given, +6 1 (parse_asm_statement)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl alloc_pool_2b38_68(_DWORD **) __asm__("FUN_00429a6e");
_DWORD *__cdecl new_asm_text_record(char text_kind) __asm__("FUN_00405dac");

_DWORD *__cdecl new_asm_text_record(char text_kind)
{
  _BYTE *record_bytes; // [esp+Ch] [ebp-8h]
  _DWORD *record; // [esp+10h] [ebp-4h] BYREF

  alloc_pool_2b38_68(&record);
  record_bytes = record;
  *record = 0;
  record_bytes[5] = text_kind;
  record_bytes[6] = 1;
  record_bytes[4] = 0;
  return record;
}
