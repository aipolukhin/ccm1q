/* 00405f2a terminate_counted_text (READ: a counted text (length byte +4, characters from +8) ended by a zero at its length) */
#include "ccm1q_raw.h"
int __cdecl terminate_counted_text(int text_record) __asm__("FUN_00405f2a");

int __cdecl terminate_counted_text(int text_record)
{
  *(_BYTE *)(*(char *)(text_record + 4) + text_record + 8) = 0;
  return text_record;
}
