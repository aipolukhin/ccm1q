/* 00454097 same_word_0c (READ: two records' words +0x0c equal) */
#include "ccm1q_raw.h"
BOOL __cdecl same_word_0c(int first_record, int second_record) __asm__("FUN_00454097");

BOOL __cdecl same_word_0c(int first_record, int second_record)
{
  return *(_DWORD *)(second_record + 12) == *(_DWORD *)(first_record + 12);
}
