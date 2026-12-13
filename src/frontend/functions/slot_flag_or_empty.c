#include "compiler_abi.h"
int __cdecl slot_flag_or_empty(int frame_slot);

int __cdecl slot_flag_or_empty(int frame_slot)
{
  return (*(unsigned char *)frame_slot & 4) != 0 || (*(unsigned char *)frame_slot & 8) != 0 || *(unsigned int *)(frame_slot + 4) == 0;
}
