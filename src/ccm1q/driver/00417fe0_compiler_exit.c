/* 00417fe0 compiler_exit (READ: the poll hook reset, the error count added, finish_output, the streams closed, release_source_stacks, print_space_sizes, exit with the errors' status) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl install_poll_hook(int) __asm__("FUN_0048e360");
extern int error_count __asm__("DAT_004b58c4");
extern int total_error_count __asm__("DAT_004a26d0");
extern int finish_output(void) __asm__("FUN_00418056");
extern int close_stream_29e0(void) __asm__("FUN_00419c92");
extern int __cdecl release_source_stacks(_DWORD) __asm__("FUN_0041b379");
extern _DWORD __cdecl close_stream_slot(FILE **) __asm__("FUN_00491390");
extern FILE *primary_source_stream __asm__("DAT_004a26a0");
extern FILE *options_stream __asm__("DAT_004a26a8");
extern int print_space_sizes(void) __asm__("FUN_0041ac80");
extern void __cdecl __noreturn ccm1q_ref_004977b0(int Code) __asm__("FUN_004977b0");
void __cdecl __noreturn compiler_exit(int count_error) __asm__("FUN_00417fe0");

void __cdecl __noreturn compiler_exit(int count_error)
{
  install_poll_hook(1);
  if ( count_error )
    ++error_count;
  total_error_count += error_count;
  finish_output();
  close_stream_29e0();
  release_source_stacks(0);
  close_stream_slot(&primary_source_stream);
  close_stream_slot(&options_stream);
  print_space_sizes();
  ccm1q_ref_004977b0(total_error_count != 0);
}
