#include "compiler_abi.h"
#include "driver_streams.h"

extern char branch_always_name[];
extern char *branch_condition_names;
int lib_fputs(const char *Buffer, FILE *Stream);
extern char branch_prefix[];
extern char fp_branch_prefix[];
int lib_fputc(int Character, FILE *Stream);
int put_label_line(char *Buffer);
void emit_branch(int condition, char *label)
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
