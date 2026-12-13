#include "compiler_abi.h"
int __cdecl init_operand_record(int record, int record_word);

int __cdecl init_operand_record(int record, int record_word)
{
  *(unsigned char *)record = 0;
  *(unsigned char *)(record + 1) = 1;
  *(unsigned short *)(record + 2) = -4;
  *(unsigned int *)(record + 12) = 0;
  *(unsigned int *)(record + 16) = 0;
  *(unsigned char *)(record + 10) = 10;
  *(unsigned int *)(record + 28) = record_word;
  return record_word;
}
