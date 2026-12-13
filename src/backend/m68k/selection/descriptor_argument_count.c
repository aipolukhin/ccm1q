#include "compiler_abi.h"
unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor);

unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor)
{
  return (descriptor->flags_and_parameter_count & 0x1FFFC) >> 2;
}
