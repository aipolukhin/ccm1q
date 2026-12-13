#include "compiler_abi.h"
extern int allocation_size;
extern int registers_taken;
extern int __cdecl backend_type_class(unsigned char *);
extern int __cdecl allocate_rule_register(char, int, char *Source);
int __cdecl class_register_free(unsigned char *type_header);

int __cdecl class_register_free(unsigned char *type_header)
{
  char type_class;
  int result;
  int saved_allocation_size;
  int saved_registers_taken;

  saved_allocation_size = allocation_size;
  saved_registers_taken = registers_taken;
  registers_taken = 0;
  type_class = backend_type_class(type_header);
  result = allocate_rule_register(type_class, -1, 0);
  allocation_size = saved_allocation_size;
  registers_taken = saved_registers_taken;
  return result;
}
