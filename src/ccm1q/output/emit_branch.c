#include "compiler_abi.h"
extern char branch_always_name[];
extern char *branch_condition_names;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char branch_prefix[];
extern FILE *asm_output;
extern char fp_branch_prefix[];
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern int __cdecl put_label_line(char *Buffer);
void __cdecl emit_branch(int condition, char *label);

void __cdecl emit_branch(int condition, char *label)
{
  char *condition_name;

  condition_name = branch_always_name;
  if ( condition != 12 )
  {
    if ( condition != 11 )
      condition_name = (&branch_condition_names)[condition];
    if ( condition < 13 )
      lib_fputs(branch_prefix, asm_output);
    else
      lib_fputs(fp_branch_prefix, asm_output);
    lib_fputs(condition_name, asm_output);
    lib_fputc(9, asm_output);
    put_label_line(label);
  }
}
