/* Test for an integer base kind with no remaining derivations. */
#include "compiler_abi.h"
extern char integer_kinds[];
int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);

int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header)
{
  return !type_header->derivation_count && integer_kinds[type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
}
