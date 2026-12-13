#include "compiler_abi.h"
int __cdecl test_and_mark_binding(int binding);

int __cdecl test_and_mark_binding(int binding)
{
  int bit_before;

  bit_before = *(unsigned char *)(*(unsigned int *)(binding + 24) + 20) & 0x20;
  *(unsigned char *)(*(unsigned int *)(binding + 24) + 20) |= 0x20u;
  return bit_before;
}
