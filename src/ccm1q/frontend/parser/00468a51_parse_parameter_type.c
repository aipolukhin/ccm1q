/* 00468a51 parse_parameter_type (READ: parse_declared_type with member_storage_class 89 (a parameter) for the call, restored after) */
#include "ccm1q_raw.h"
extern char member_storage_class __asm__("DAT_004bccd0");
extern int __cdecl parse_declared_type(_DWORD *, int, int) __asm__("FUN_00437ce9");
int __cdecl parse_parameter_type(_DWORD *specifier_type, int declared_type, int declarator_flags) __asm__("FUN_00468a51");

int __cdecl parse_parameter_type(_DWORD *specifier_type, int declared_type, int declarator_flags)
{
  int result; // eax
  char saved_storage_class; // [esp+Ch] [ebp-8h]

  saved_storage_class = member_storage_class;
  member_storage_class = 89;
  result = parse_declared_type(specifier_type, declared_type, declarator_flags);
  member_storage_class = saved_storage_class;
  return result;
}
