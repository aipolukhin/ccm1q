/* 00452af5 set_tagged_word (READ: the record's +4 the low 28 bits of the word with the 3-bit tag at bit 28 (extend_lives)) */
#include "ccm1q_raw.h"
int __cdecl set_tagged_word(int event_address, char location_kind, int location_value) __asm__("FUN_00452af5");

int __cdecl set_tagged_word(int event_address, char location_kind, int location_value)
{
  int result; // eax

  result = location_value & 0xFFFFFFF | ((location_kind & 7) << 28);
  *(_DWORD *)(event_address + 4) = result;
  return result;
}
