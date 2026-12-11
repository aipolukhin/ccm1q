/* 00417f3f global_register_number (READ: external_declarations: the register of a file-scope register-class name: the first reserved_register_specs slot (register >= 0 to the end) whose name text (-r register=name) equals it (strcmp); none: -1 (the low halfword). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int reserved_register_specs[] __asm__("DAT_004a26d8");
extern char *reserved_register_names __asm__("DAT_004a26dc");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
wctype_t __cdecl global_register_number(const char *variable_name) __asm__("FUN_00417f3f");

wctype_t __cdecl global_register_number(const char *variable_name)
{
  int not_found; // eax
  int spec_index; // [esp+Ch] [ebp-4h]

  for ( spec_index = 0; reserved_register_specs[2 * spec_index] >= 0; ++spec_index )
  {
    if ( (&reserved_register_names)[2 * spec_index] && !lib_strcmp((&reserved_register_names)[2 * spec_index], variable_name) )
      return reserved_register_specs[2 * spec_index];
  }
  LOWORD(not_found) = -1;
  return not_found;
}
