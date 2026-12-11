/* 00407c27 type_fits_register (READ: backend_select_result_rule of the type class needs no non-register path) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsRuleCandidate *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");
BOOL __cdecl type_fits_register(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00407c27");

BOOL __cdecl type_fits_register(SdsTypeHeaderCandidate *type_header)
{
  int type_class; // eax
  int requires_nonregister_path; // [esp+Ch] [ebp-4h] BYREF

  type_class = backend_type_class(type_header);
  backend_select_result_rule(type_class, &requires_nonregister_path);
  return requires_nonregister_path == 0;
}
