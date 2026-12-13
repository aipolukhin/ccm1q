#include "compiler_abi.h"
extern int ccm_derivation_kind(SdsTypeHeader *type_header);
int header_is_function(SdsTypeHeader *type_header)
{
  return ccm_derivation_kind(type_header) == 2;
}
