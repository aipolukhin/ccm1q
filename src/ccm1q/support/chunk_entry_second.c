#include "compiler_abi.h"
int __cdecl chunk_entry_second(int iterator_address);

int __cdecl chunk_entry_second(int iterator_address)
{
  return *(unsigned int *)(*(unsigned int *)(iterator_address + 4) + 8 * *(unsigned int *)(iterator_address + 8) + 12);
}
