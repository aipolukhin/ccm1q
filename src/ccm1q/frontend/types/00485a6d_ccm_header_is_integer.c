/* 00485a6d. Test for an integer base kind with no remaining derivations. */
#include "ccm1q_raw.h"
extern char integer_kinds[] __asm__("DAT_004bb8b0");
int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");

int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header)
{
  return !type_header->derivation_count && integer_kinds[type_header->kind_qualifiers & 0xF];
}
