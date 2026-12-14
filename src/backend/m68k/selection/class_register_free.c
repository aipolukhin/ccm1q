#include "declarator_types.h"

extern int allocation_size;
extern int registers_taken;
int backend_type_class(SdsTypeHeader *type_header);
int allocate_rule_register(char, int, char *Source);
int class_register_free(SdsTypeHeader *type_header)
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
