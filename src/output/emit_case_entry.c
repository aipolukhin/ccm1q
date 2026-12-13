#include "compiler_abi.h"
extern unsigned char *__cdecl gensym(unsigned int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_empty_20[];
extern char str_case_0x[];
extern char emit_case_entry_trace_end[];
int __cdecl emit_case_entry(const char *directive, const char *base, int case_record, int case_value);

int __cdecl emit_case_entry(const char *directive, const char *base, int case_record, int case_value)
{
  const char *label;

  label = gensym(*(unsigned int *)(case_record + 12));
  lib_fprintf(asm_output, str_empty_20, directive, label, base);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, emit_case_entry_trace_end);
}
