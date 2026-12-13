#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);

int __cdecl derivation_has_kind8(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 8) != 0;
}
