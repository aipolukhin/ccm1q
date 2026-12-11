/* 00405e89 split_asm_text_record (READ: an asm text record ended, then two records of its kind chained after it: one of +6 2 holding the word given at +8, one empty (+6 1)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl alloc_pool_2b38_68(int *) __asm__("FUN_00429a6e");
int __cdecl split_asm_text_record(int text_record, int record_word) __asm__("FUN_00405e89");

int __cdecl split_asm_text_record(int text_record, int record_word)
{
  char kind; // [esp+Ch] [ebp-8h]
  int record; // [esp+10h] [ebp-4h]
  int word_record; // [esp+10h] [ebp-4h]
  int empty_record; // [esp+10h] [ebp-4h]

  record = text_record;
  *(_BYTE *)(*(char *)(text_record + 4) + text_record + 8) = 0;
  kind = *(_BYTE *)(record + 5);
  alloc_pool_2b38_68(&text_record);
  *(_DWORD *)record = text_record;
  word_record = text_record;
  *(_BYTE *)(text_record + 5) = kind;
  *(_BYTE *)(word_record + 6) = 2;
  *(_DWORD *)(word_record + 8) = record_word;
  alloc_pool_2b38_68(&text_record);
  *(_DWORD *)word_record = text_record;
  empty_record = text_record;
  *(_BYTE *)(text_record + 5) = kind;
  *(_BYTE *)(empty_record + 6) = 1;
  *(_DWORD *)empty_record = 0;
  *(_BYTE *)(empty_record + 4) = 0;
  return text_record;
}
