#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);

int __cdecl derivation_has_kind16(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 0x10) != 0;
}
