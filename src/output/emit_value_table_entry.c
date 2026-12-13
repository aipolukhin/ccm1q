#include "compiler_abi.h"
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_0x_3[];
extern char str_case_0x[];
extern char value_entry_line_end[];
int __cdecl emit_value_table_entry(const char *directive, int entry_value, int case_value);

int __cdecl emit_value_table_entry(const char *directive, int entry_value, int case_value)
{
  lib_fprintf(asm_output, str_0x_3, directive, entry_value);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, value_entry_line_end);
}
