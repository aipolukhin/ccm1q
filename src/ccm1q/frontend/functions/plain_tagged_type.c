#include "compiler_abi.h"
int __cdecl plain_tagged_type(unsigned char *type_bytes);

int __cdecl plain_tagged_type(unsigned char *type_bytes)
{
  int result;
  int base_kind;

  result = false;
  if ( !type_bytes[1] )
  {
    base_kind = *type_bytes & 0xF;
    if ( base_kind == 10 || base_kind == 12 || base_kind == 9 )
      return true;
  }
  return result;
}
