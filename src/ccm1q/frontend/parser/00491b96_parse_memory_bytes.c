/* 00491b96 parse_memory_bytes (READ: IDA 00491b96: signed integer with one optional K or M suffix scaled in a 32-bit word.) */
#include "ccm1q_raw.h"
extern long __cdecl lib_strtol(const char *, char **, int) __asm__("_strtol");
int __cdecl parse_memory_bytes(const char *text, char **end, int radix) __asm__("FUN_00491b96");

int __cdecl parse_memory_bytes(const char *text, char **end, int radix)
{
  unsigned int bytes = lib_strtol(text, end, radix);

  if (*end == text)
    return 0;
  if (**end == 'k' || **end == 'K')
  {
    bytes <<= 10;
    ++*end;
  }
  else if (**end == 'm' || **end == 'M')
  {
    bytes <<= 20;
    ++*end;
  }
  return (int)bytes;
}
