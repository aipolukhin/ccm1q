#include "compiler_abi.h"
extern unsigned int __cdecl allocate_asm_text_record(int *);
int __cdecl split_asm_text_record(int text_record, int record_word);

int __cdecl split_asm_text_record(int text_record, int record_word)
{
  char kind;
  int record;
  int word_record;
  int empty_record;

  record = text_record;
  *(unsigned char *)(*(char *)(text_record + 4) + text_record + 8) = 0;
  kind = *(unsigned char *)(record + 5);
  allocate_asm_text_record(&text_record);
  *(unsigned int *)record = text_record;
  word_record = text_record;
  *(unsigned char *)(text_record + 5) = kind;
  *(unsigned char *)(word_record + 6) = 2;
  *(unsigned int *)(word_record + 8) = record_word;
  allocate_asm_text_record(&text_record);
  *(unsigned int *)word_record = text_record;
  empty_record = text_record;
  *(unsigned char *)(text_record + 5) = kind;
  *(unsigned char *)(empty_record + 6) = 1;
  *(unsigned int *)empty_record = 0;
  *(unsigned char *)(empty_record + 4) = 0;
  return text_record;
}
