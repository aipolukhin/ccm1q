/* 00418c10 set_presumed_source (READ: presumed_file_name the name (fatal at 1026 characters), source_file_name and diagnostic_position cleared, the position hook format_current_position) */
#include "ccm1q_raw.h"
extern int __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_source_filename_too_long[] __asm__("s_source_filename_too_long_004a2904");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char presumed_file_name __asm__("DAT_004a2e30");
extern char source_file_name __asm__("DAT_004a3238");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern int (__cdecl *ccm1q_ref_004b58e0)(_DWORD) __asm__("DAT_004b58e0");
extern int format_current_position() __asm__("FUN_00418c6b");
char *__cdecl set_presumed_source(char *name) __asm__("FUN_00418c10");

char *__cdecl set_presumed_source(char *name)
{
  char *result; // eax

  if ( lib_strlen(name) >= 0x402 )
    report_fatal_error(str_source_filename_too_long);
  result = lib_strcpy(&presumed_file_name, name);
  source_file_name = 0;
  diagnostic_position = 0;
  ccm1q_ref_004b58e0 = (int)format_current_position;
  return result;
}
