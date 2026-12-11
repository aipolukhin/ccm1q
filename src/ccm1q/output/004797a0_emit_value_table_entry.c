/* 004797a0 emit_value_table_entry (READ: a value table line '\t<directive>\t0x<value>' with its '; case %lu(0x%lX)' comment (switch_sdirect). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_0x_004ae450[] __asm__("s_%s_0x%lX_004ae450");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern char value_entry_line_end[] __asm__("DAT_004ae45c");
int __cdecl emit_value_table_entry(const char *directive, int entry_value, int case_value) __asm__("FUN_004797a0");

int __cdecl emit_value_table_entry(const char *directive, int entry_value, int case_value)
{
  lib_fprintf(asm_output, str_0x_004ae450, directive, entry_value);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, value_entry_line_end);
}
