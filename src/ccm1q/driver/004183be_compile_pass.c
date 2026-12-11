/* 004183be compile_pass (READ: pass 1 options, pass 2 per source file) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004a279c __asm__("DAT_004a279c");
extern int __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_no_input_file_specified[] __asm__("s_no_input_file_specified_004a2818");
extern char opt_1a __asm__("DAT_004be65a");
extern char opt_1b __asm__("DAT_004be65b");
extern char opt_1c __asm__("DAT_004be65c");
extern char opt_1d __asm__("DAT_004be65d");
extern char opt_32 __asm__("DAT_004be672");
extern char opt_34 __asm__("DAT_004be674");
extern char opt_33 __asm__("DAT_004be673");
extern int open_token_space(void) __asm__("FUN_0041ac40");
extern int open_listing_output(void) __asm__("FUN_00419c40");
extern unsigned int init_backend_tables() __asm__("FUN_00439929");
extern char str_cannot_use_o_with_multiple_sour[] __asm__("s_cannot_use_-o_with_multiple_sour_004a2830");
extern char output_file_given __asm__("DAT_004a26b4");
extern int ccm1q_ref_004a26a0 __asm__("DAT_004a26a0");
extern int __cdecl ccm1q_open_output(char *FileName, char *Mode) __asm__("FUN_00491400");
extern char ccm1q_ref_004b5624[] __asm__("DAT_004b5624");
extern int reset_pool_2b20(void) __asm__("FUN_0041b228");
extern int reset_symbol_tables(void) __asm__("FUN_0047b41a");
extern char include_unit_flag __asm__("DAT_004bdb02");
extern int final_output __asm__("DAT_004a26bc");
extern char *__cdecl begin_source_file(int, char *Source, int) __asm__("FUN_0041b290");
extern char opt_18 __asm__("DAT_004be658");
extern int __cdecl begin_unit(char *Source, int) __asm__("FUN_00439beb");
extern int compile_unit(void) __asm__("FUN_0043a046");
extern _DWORD __cdecl lib_setjmp3(_DWORD, _DWORD) __asm__("__setjmp3");
extern jmp_buf compile_abort_jump __asm__("DAT_004be6c0");
extern int __cdecl release_source_stacks(_DWORD) __asm__("FUN_0041b379");
extern _DWORD __cdecl close_stream_slot(int *) __asm__("FUN_00491390");
extern int finish_output() __asm__("FUN_00418056");
extern int ccm1q_ref_004a26d0 __asm__("DAT_004a26d0");
extern int error_count __asm__("DAT_004b58c4");
void __cdecl compile_pass(int pass_number, char *source_name) __asm__("FUN_004183be");

/* Command-line input for the default output name, even if the scanner starts a logical unit first. */
const char *translation_unit_input_name;

void __cdecl compile_pass(int pass_number, char *source_name)
{
  if ( pass_number == 1 )
  {
    if ( source_name )
    {
      ++ccm1q_ref_004a279c;
    }
    else
    {
      if ( !ccm1q_ref_004a279c )
        report_fatal_error(str_no_input_file_specified);
      if ( opt_1b )
        opt_1a = 1;
      if ( opt_1d )
        opt_1c = 1;
      if ( opt_34 || opt_33 )
        opt_32 = 1;
      open_token_space();
      open_listing_output();
      init_backend_tables();
    }
  }
  else if ( pass_number == 2 && source_name )
  {
    if ( output_file_given && ccm1q_ref_004a279c > 1 )
      report_fatal_error(str_cannot_use_o_with_multiple_sour);
    if ( !lib_setjmp3(compile_abort_jump, 0) )
    {
      ccm1q_ref_004a26a0 = ccm1q_open_output(source_name, ccm1q_ref_004b5624);
      reset_pool_2b20();
      reset_symbol_tables();
      include_unit_flag = 0;
      translation_unit_input_name = source_name;
      begin_source_file(ccm1q_ref_004a26a0, source_name, opt_18);
      if ( !final_output )
        begin_unit(source_name, 0);
      compile_unit();
    }
    translation_unit_input_name = 0;
    release_source_stacks(0);
    close_stream_slot(&ccm1q_ref_004a26a0);
    finish_output();
    ccm1q_ref_004a26d0 += error_count;
    error_count = 0;
  }
}
