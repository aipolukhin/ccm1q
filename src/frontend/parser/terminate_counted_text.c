#include "compiler_abi.h"
int __cdecl terminate_counted_text(int text_record);

int __cdecl terminate_counted_text(int text_record)
{
  *(unsigned char *)(*(char *)(text_record + 4) + text_record + 8) = 0;
  return text_record;
}
