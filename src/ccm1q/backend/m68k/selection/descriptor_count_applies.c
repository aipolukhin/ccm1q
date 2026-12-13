#include "compiler_abi.h"
int __cdecl descriptor_count_applies(unsigned int flags_04);

int __cdecl descriptor_count_applies(unsigned int flags_04)
{
  return (flags_04 & 2) == 0 || (flags_04 & 0x1FFFC) != 0;
}
