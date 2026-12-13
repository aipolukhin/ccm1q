/* No virtual-base offset slot is needed. */
#include "compiler_abi.h"

int cxx_needs_virtual_base_offset_slot(const SdsSymbol *virtual_base_type)
{

  (void)virtual_base_type;
  return 0;
}
