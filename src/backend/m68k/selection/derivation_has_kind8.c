#include "compiler_abi.h"
extern int ccm_derivation_kind(SdsTypeHeader *type_header);
int derivation_has_kind8(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 8) != 0;
}
