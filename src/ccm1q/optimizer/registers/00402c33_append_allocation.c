/* 00402c33 append_allocation (READ: links a binding at the end of the allocation list (DAT_004b7090 / DAT_004b7098)) */
#include "ccm1q_raw.h"
extern int allocation_list_tail __asm__("DAT_004b7098");
extern int allocation_list_head __asm__("DAT_004b7090");
int __cdecl append_allocation(int binding) __asm__("FUN_00402c33");

int __cdecl append_allocation(int binding)
{
  *(_DWORD *)(binding + 16) = 0;
  if ( allocation_list_tail )
    *(_DWORD *)(allocation_list_tail + 16) = binding;
  else
    allocation_list_head = binding;
  allocation_list_tail = binding;
  return binding;
}
