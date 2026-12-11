/* 00418282 sds_main (READ: entry: usage: %s optfile source.c ...; three passes over the files) */
#include "ccm1q_raw.h"
extern int error_count __asm__("DAT_004b58c4");
extern int ccm1q_ref_004a26d0 __asm__("DAT_004a26d0");
extern void (__cdecl *__cdecl install_poll_hook(void (__cdecl *)(int)))(int) __asm__("FUN_0048e360");
extern void __cdecl __noreturn compiler_exit(int a1) __asm__("FUN_00417fe0");
extern int __cdecl init_diagnostics(char *Str) __asm__("FUN_00418d20");
extern char str_cc68000[] __asm__("s_cc68000_004abf70");
extern int close_all_handles() __asm__("FUN_00491670");
extern _BYTE *clear_operand_text_slots() __asm__("FUN_0041a5f0");
extern int init_digit_values() __asm__("FUN_0048f310");
extern int init_register_placeholders() __asm__("FUN_00467575");
extern char **copy_region_names() __asm__("FUN_00418379");
extern int __cdecl report_fatal_with_text(char *Format, int) __asm__("FUN_00490630");
extern char str_usage_optfile_source_c[] __asm__("s_usage:_%s_optfile_source.c_..._004a27f8");
extern int report_program_name __asm__("PTR_DAT_004b58d4");
extern __int16 __cdecl read_options_file(char *FileName) __asm__("FUN_00418554");
extern void __cdecl compile_pass(int, char *Source) __asm__("FUN_004183be");
extern void __cdecl __noreturn fatal_exit(int a1) __asm__("FUN_00417fbb");
int __cdecl __noreturn sds_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");

int __cdecl __noreturn sds_main(int argc, const char **argv, const char **envp)
{
  int pass_number; // [esp+Ch] [ebp-8h]
  int file_index; // [esp+10h] [ebp-4h]

  error_count = 0;
  ccm1q_ref_004a26d0 = 0;
  install_poll_hook((void (__cdecl *)(int))compiler_exit);
  init_diagnostics(str_cc68000);
  close_all_handles();
  clear_operand_text_slots();
  init_digit_values();
  init_register_placeholders();
  copy_region_names();
  if ( argc < 3 )
    report_fatal_with_text(str_usage_optfile_source_c, report_program_name);
  read_options_file((char *)argv[1]);
  for ( pass_number = 0; pass_number < 3; ++pass_number )
  {
    for ( file_index = 2; file_index < argc; ++file_index )
      compile_pass(pass_number, (char *)argv[file_index]);
    compile_pass(pass_number, nullptr);
  }
  fatal_exit(0);
}
