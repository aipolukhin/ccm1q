#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(int);
int __cdecl type_base_code(unsigned char *header_bytes);

int __cdecl type_base_code(unsigned char *header_bytes)
{
  int kind;

  kind = ccm_derivation_kind((int)header_bytes);
  if ( kind )
  {
    if ( kind == 2 )
    {
      return 512;
    }
    else if ( kind == 3 )
    {
      return 768;
    }
    else
    {
      return 256;
    }
  }
  else if ( (*header_bytes & 0xF) == 0xC )
  {
    return 10;
  }
  else
  {
    return *header_bytes & 0xF;
  }
}
