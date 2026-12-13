/* The sole caller tests whether it must add a :vboa record. This version returns zero in EAX without reading the argument. */
#include "compiler_abi.h"
int __cdecl cxx_needs_virtual_base_offset_slot(const SdsSymbol *virtual_base_type);

int __cdecl cxx_needs_virtual_base_offset_slot(const SdsSymbol *virtual_base_type)
{
   
  (void)virtual_base_type;
  return 0;
}
