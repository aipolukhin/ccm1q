#include "compiler_abi.h"
extern unsigned int __cdecl allocate_asm_text_record(unsigned int **);
unsigned int *__cdecl new_asm_text_record(char text_kind);

unsigned int *__cdecl new_asm_text_record(char text_kind)
{
  unsigned char *record_bytes;
  unsigned int *record;

  allocate_asm_text_record(&record);
  record_bytes = record;
  *record = 0;
  record_bytes[5] = text_kind;
  record_bytes[6] = 1;
  record_bytes[4] = 0;
  return record;
}
