/* 00490e00 derive_output_name (READ: open_assembly_output without an output name: the input's base name (path_basename) without its last suffix (stem_end_offset) and the given suffix in derived_output_name; the value that name when it differs from the input's base name (paths_differ), else 0 (the caller's "file name conflict"). Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char *__cdecl path_basename(char *Str) __asm__("FUN_004906eb");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char derived_output_name[52] __asm__("DAT_004b5880");
extern int __cdecl stem_end_offset(char *) __asm__("FUN_00490786");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern _DWORD __cdecl paths_differ(char *, char *) __asm__("FUN_00495610");
char *__cdecl derive_output_name(char *input_name, char *suffix) __asm__("FUN_00490e00");

char *__cdecl derive_output_name(char *input_name, char *suffix)
{
  char *input_base; // eax
  char *input_base_again; // eax

  input_base = path_basename(input_name);
  lib_strcpy(derived_output_name, input_base);
  derived_output_name[stem_end_offset(derived_output_name)] = 0;
  lib_strcat(derived_output_name, suffix);
  input_base_again = path_basename(input_name);
  if ( paths_differ(input_base_again, derived_output_name) )
    return derived_output_name;
  else
    return nullptr;
}
