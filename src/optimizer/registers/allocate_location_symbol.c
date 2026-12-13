#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *symbol_pool;
int *__cdecl allocate_location_symbol(int *result_slot);

int *__cdecl allocate_location_symbol(int *result_slot)
{
  int symbol;

  *result_slot = bufd_ptrs(symbol_pool, 52);
  symbol = *result_slot;
  *(unsigned int *)symbol = 0;
  *(unsigned int *)(symbol + 4) = 0;
  *(unsigned short *)(symbol + 16) = 0;
  *(unsigned int *)(symbol + 12) = 0;
  *(unsigned short *)(symbol + 18) = 0;
  *(unsigned char *)(symbol + 21) = 0;
  *(unsigned char *)(symbol + 20) = 81;
  *(unsigned int *)(symbol + 8) = 64;
  *(unsigned char *)(symbol + 24) = 0;
  *(unsigned char *)(symbol + 25) = 0;
  *(unsigned int *)(symbol + 32) = 0;
  *(unsigned char *)(symbol + 48) = 0;
  return result_slot;
}
