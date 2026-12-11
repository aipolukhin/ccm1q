/* 00405df4 append_asm_text_char (READ: a character appended to an asm text record (its length byte +4, text from +8); a full one (57 or more) ended and a new record of its kind chained after it) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl alloc_pool_2b38_68(int *) __asm__("FUN_00429a6e");
int __cdecl append_asm_text_char(int text_record, char character) __asm__("FUN_00405df4");

int __cdecl append_asm_text_char(int text_record, char character)
{
  char kind; // [esp+Ch] [ebp-8h]
  int record; // [esp+10h] [ebp-4h]

  record = text_record;
  if ( (unsigned int)*(char *)(text_record + 4) >= 0x39 )
  {
    *(_BYTE *)(*(char *)(text_record + 4) + text_record + 8) = 0;
    kind = *(_BYTE *)(record + 5);
    alloc_pool_2b38_68(&text_record);
    *(_DWORD *)record = text_record;
    record = text_record;
    *(_BYTE *)(text_record + 5) = kind;
    *(_BYTE *)(record + 6) = 1;
    *(_DWORD *)record = 0;
    *(_BYTE *)(record + 4) = 0;
  }
  *(_BYTE *)((char)(*(_BYTE *)(record + 4))++ + record + 8) = character;
  return text_record;
}
