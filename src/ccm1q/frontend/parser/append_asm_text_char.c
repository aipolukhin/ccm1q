#include "compiler_abi.h"
extern unsigned int __cdecl allocate_asm_text_record(int *);
int __cdecl append_asm_text_char(int text_record, char character);

int __cdecl append_asm_text_char(int text_record, char character)
{
  char kind;
  int record;

  record = text_record;
  if ( (unsigned int)*(char *)(text_record + 4) >= 0x39 )
  {
    *(unsigned char *)(*(char *)(text_record + 4) + text_record + 8) = 0;
    kind = *(unsigned char *)(record + 5);
    allocate_asm_text_record(&text_record);
    *(unsigned int *)record = text_record;
    record = text_record;
    *(unsigned char *)(text_record + 5) = kind;
    *(unsigned char *)(record + 6) = 1;
    *(unsigned int *)record = 0;
    *(unsigned char *)(record + 4) = 0;
  }
  *(unsigned char *)((char)(*(unsigned char *)(record + 4))++ + record + 8) = character;
  return text_record;
}
