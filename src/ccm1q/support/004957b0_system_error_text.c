/* 004957b0 system_error_text (READ: report_diagnostic for an I/O diagnostic (class 0x80): the C library's text of lib_errno (lib_sys_errlist below lib_sys_nerr, else "system error code = %d") and a newline into the buffer; the value sprintf's. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char ccm1q_ref_004b5ec4[] __asm__("DAT_004b5ec4");
extern char *lib_sys_errlist[44] __asm__("PTR_s_No_error_004b65b8");
extern int lib_errno __asm__("DAT_004b6530");
extern char str_system_error_code[] __asm__("s_system_error_code_=_%d_004b5eac");
extern int lib_sys_nerr __asm__("DAT_004b6668");
int __cdecl system_error_text(char *text_buffer) __asm__("FUN_004957b0");

int __cdecl system_error_text(char *text_buffer)
{
  if ( lib_sys_nerr > lib_errno )
    return lib_sprintf(text_buffer, ccm1q_ref_004b5ec4, lib_sys_errlist[lib_errno]);
  else
    return lib_sprintf(text_buffer, str_system_error_code, lib_errno);
}
