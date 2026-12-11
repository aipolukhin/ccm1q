/* 00418d20 init_diagnostics (READ: set_program_path of the program name, set_report_context with its base name and fatal_error_exit, the resync hook error_resync) */
#include "ccm1q_raw.h"
extern char *__cdecl set_program_path(char *Str) __asm__("FUN_004907da");
extern int __cdecl set_report_context(const char *program_name, void (__cdecl *on_fatal_exit)(void)) __asm__("FUN_00490ee0");
extern void __noreturn fatal_error_exit(void) __asm__("FUN_00418d4f");
extern int (__cdecl *resync_hook)(_DWORD) __asm__("DAT_004b58e4");
extern int __cdecl error_resync(__int16) __asm__("FUN_00418d64");
int __cdecl init_diagnostics(char *program_name) __asm__("FUN_00418d20");

int __cdecl init_diagnostics(char *program_name)
{
  char *program_base_name; // eax
  int result; // eax

  program_base_name = set_program_path(program_name);
  result = set_report_context(program_base_name, fatal_error_exit);
  resync_hook = (int (__cdecl *)(_DWORD))error_resync;
  return result;
}
