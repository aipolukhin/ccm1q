/* 0047e6d8 init_operand_record (READ: an operand record's fields set (+0 0, +1 1, +2 -4, +0x0c and +0x10 0, +0x0a 10, +0x1c the value given), the value it) */
#include "ccm1q_raw.h"
int __cdecl init_operand_record(int record, int record_word) __asm__("FUN_0047e6d8");

int __cdecl init_operand_record(int record, int record_word)
{
  *(_BYTE *)record = 0;
  *(_BYTE *)(record + 1) = 1;
  *(_WORD *)(record + 2) = -4;
  *(_DWORD *)(record + 12) = 0;
  *(_DWORD *)(record + 16) = 0;
  *(_BYTE *)(record + 10) = 10;
  *(_DWORD *)(record + 28) = record_word;
  return record_word;
}
