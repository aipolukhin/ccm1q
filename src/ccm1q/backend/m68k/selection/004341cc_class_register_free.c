/* 004341cc class_register_free (READ: allocate_rule_register of the header's class with registers_taken 0, taken and frame size put back) */
#include "ccm1q_raw.h"
extern int allocation_size __asm__("DAT_004bdc20");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl backend_type_class(_BYTE *) __asm__("FUN_00486135");
extern int __cdecl allocate_rule_register(char a1, int a2, char *Source) __asm__("FUN_004340d0");
int __cdecl class_register_free(_BYTE *type_header) __asm__("FUN_004341cc");

int __cdecl class_register_free(_BYTE *type_header)
{
  char type_class; // al
  int result; // eax
  int saved_allocation_size; // [esp+10h] [ebp-8h]
  int saved_registers_taken; // [esp+14h] [ebp-4h]

  saved_allocation_size = allocation_size;
  saved_registers_taken = registers_taken;
  registers_taken = 0;
  type_class = backend_type_class(type_header);
  result = allocate_rule_register(type_class, -1, nullptr);
  allocation_size = saved_allocation_size;
  registers_taken = saved_registers_taken;
  return result;
}
