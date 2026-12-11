/* 00483484 peep_finish (READ: peeplab(NULL, 0)) */
#include "ccm1q_raw.h"
extern int __cdecl peeplab(char *Source, size_t Count) __asm__("FUN_00481f2c");
int peep_finish() __asm__("FUN_00483484");

int peep_finish()
{
  return peeplab(nullptr, 0);
}
