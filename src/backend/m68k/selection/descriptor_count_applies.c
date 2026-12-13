#include "compiler_abi.h"
int __cdecl descriptor_count_applies(unsigned int flags_and_parameter_count);

int __cdecl descriptor_count_applies(unsigned int flags_and_parameter_count)
{
  return (flags_and_parameter_count & 2) == 0 || (flags_and_parameter_count & 0x1FFFC) != 0;
}
