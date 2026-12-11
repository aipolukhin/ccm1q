/* 0047822d emit_default_entry (READ: a switch table line: tab, the directive, tab, _label-_base and "; default" (gensym of the number)) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym(unsigned int a1) __asm__("FUN_004057f5");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_empty_004ae1d4[] __asm__("s_%s__%s-_%s%s_004ae1d4");
extern char str_default[] __asm__("s_;_default_004ae2d8");
int __cdecl emit_default_entry(const char *directive, const char *base, unsigned int label_number) __asm__("FUN_0047822d");

int __cdecl emit_default_entry(const char *directive, const char *base, unsigned int label_number)
{
  const char *label; // eax

  label = gensym(label_number);
  return lib_fprintf(asm_output, str_empty_004ae1d4, directive, label, base, str_default);
}
