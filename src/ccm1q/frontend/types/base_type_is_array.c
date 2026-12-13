#include "compiler_abi.h"
extern int __cdecl type_base_code(unsigned char *);
int __cdecl base_type_is_array(unsigned char *type_header);

int __cdecl base_type_is_array(unsigned char *type_header)
{
  return type_base_code(type_header) == 768;
}
