/* 00491640 flush_stream (READ: C runtime: fflush and its error hook) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fflush(FILE *Stream) __asm__("_fflush");
extern int report_stream_failure(void) __asm__("FUN_00494560");
int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");

int __cdecl flush_stream(FILE *Stream)
{
  int result; // eax

  result = lib_fflush(Stream);
  if ( result )
    return report_stream_failure();
  return result;
}
