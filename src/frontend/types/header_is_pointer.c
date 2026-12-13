#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
int __cdecl header_is_pointer(SdsTypeHeader *type_header);

int __cdecl header_is_pointer(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 4) != 0;
}
