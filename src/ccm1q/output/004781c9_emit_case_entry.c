/* 004781c9 emit_case_entry (READ: a switch table line: tab, the directive, tab, _label-_base and "; case n(0xn)" (gensym of the case's +0x0c)) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym(unsigned int a1) __asm__("FUN_004057f5");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_empty_004ae1c4[] __asm__("s_%s__%s-_%s_004ae1c4");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern char ccm1q_ref_004ae1d0[] __asm__("DAT_004ae1d0");
int __cdecl emit_case_entry(const char *directive, const char *base, int case_record, int case_value) __asm__("FUN_004781c9");

int __cdecl emit_case_entry(const char *directive, const char *base, int case_record, int case_value)
{
  const char *label; // eax

  label = gensym(*(_DWORD *)(case_record + 12));
  lib_fprintf(asm_output, str_empty_004ae1c4, directive, label, base);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, ccm1q_ref_004ae1d0);
}
