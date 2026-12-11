/* 00419770 set_source_stream (READ: the source stream DAT_004b71c0 the one given, its line DAT_004a29c8 the one given (1 for none), at a line start (DAT_004a29d0)) */
#include "ccm1q_raw.h"
extern FILE *ccm1q_ref_004b71c0 __asm__("DAT_004b71c0");
extern int ccm1q_ref_004a29c8 __asm__("DAT_004a29c8");
extern int ccm1q_ref_004a29d0 __asm__("DAT_004a29d0");
int __cdecl set_source_stream(FILE *stream, int first_line) __asm__("FUN_00419770");

int __cdecl set_source_stream(FILE *stream, int first_line)
{
  int result; // eax

  ccm1q_ref_004b71c0 = stream;
  result = first_line;
  ccm1q_ref_004a29c8 = first_line;
  if ( !first_line )
    ccm1q_ref_004a29c8 = 1;
  ccm1q_ref_004a29d0 = 1;
  return result;
}
