/* Inverse of init_diagnostics (00418d20), from its code: the program path set from the name
   (set_program_path), the report context set to its base name with fatal_error_exit as the
   exit (set_report_context), and the resync hook error_resync.  So the trace (the two
   records) and the hook after give the name (inv_init_diagnostics_member: 1, or 0; the hook
   before overwritten: any). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int resync_hook_diagnostics __asm__("DAT_004b58e4");
extern void __cdecl fatal_error_exit_diagnostics(void) __asm__("FUN_00418d4f");
extern int __cdecl error_resync_diagnostics(short resync_flags) __asm__("FUN_00418d64");
int inv_init_diagnostics_member(const char *program_name, int value, const InvDriverCall *calls, int count)
{
  return count == 2 && calls[0].kind == INV_DRIVER_SET_PROGRAM_PATH && calls[0].a == (unsigned int)program_name && calls[1].kind == INV_DRIVER_REPORT_CONTEXT
         && calls[1].a == calls[0].value && calls[1].b == (unsigned int)fatal_error_exit_diagnostics && (int)calls[1].value == value
         && resync_hook_diagnostics == (unsigned int)error_resync_diagnostics;
}
