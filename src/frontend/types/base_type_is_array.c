#include "compiler_abi.h"

int type_base_code(unsigned char *);
int base_type_is_array(unsigned char *type_header)
{
  return type_base_code(type_header) == 768;
}
