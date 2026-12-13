#include "compiler_abi.h"
int __cdecl set_tagged_word(int event_address, char location_kind, int location_value);

int __cdecl set_tagged_word(int event_address, char location_kind, int location_value)
{
  int result;

  result = location_value & 0xFFFFFFF | ((location_kind & 7) << 28);
  *(unsigned int *)(event_address + 4) = result;
  return result;
}
