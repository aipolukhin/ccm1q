#include "compiler_abi.h"
int __cdecl descriptor_class_code(int descriptor_flags);

int __cdecl descriptor_class_code(int descriptor_flags)
{
  return (descriptor_flags & 1) + 4 * ((unsigned char)(descriptor_flags & 2) >> 1) - 2 * ((descriptor_flags & 0x1FFFC) == 0) + 2;
}
