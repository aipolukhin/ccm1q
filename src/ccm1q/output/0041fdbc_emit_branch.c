/* 0041fdbc emit_branch (READ: branch mnemonic by condition index (branch_condition_names) + label text) */
#include "ccm1q_raw.h"
extern char branch_always_name[] __asm__("DAT_004a46bc");
extern char *branch_condition_names __asm__("PTR_DAT_004abfe0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char branch_prefix[] __asm__("DAT_004a46c4");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char fp_branch_prefix[] __asm__("DAT_004a46c0");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
extern int __cdecl put_label_line(char *Buffer) __asm__("FUN_00454bfc");
void __cdecl emit_branch(int condition, char *label) __asm__("FUN_0041fdbc");

void __cdecl emit_branch(int condition, char *label)
{
  char *condition_name; // [esp+Ch] [ebp-4h]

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
