#include "compiler_abi.h"
extern int __cdecl type_base_code(unsigned char *);
int __cdecl type_base_code_scalar(unsigned char *type_header);

int __cdecl type_base_code_scalar(unsigned char *type_header)
{
  int base_kind;

  base_kind = type_base_code(type_header);
  return base_kind == 10 || base_kind == 768 || base_kind == 512;
}
