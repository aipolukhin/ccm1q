/* 00485cd7 header_is_scalar (READ: header_is_arithmetic or header_is_pointer (C++: a reference, 0042f5bd)) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_arithmetic(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485b6f");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485cd7");

BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type_header)
{
  return header_is_arithmetic(type_header) || header_is_pointer(type_header) || opt_50_dialect && derivation_has_kind16(type_header);
}
