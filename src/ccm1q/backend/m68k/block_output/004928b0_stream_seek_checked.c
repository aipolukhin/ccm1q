/* 004928b0 stream_seek_checked (READ: flush, clearerr, fseek, its error handler) */
#include "ccm1q_raw.h"
extern int __cdecl flush_stream(FILE *Stream) __asm__("FUN_00491640");
extern void __cdecl lib_clearerr(FILE *Stream) __asm__("_clearerr");
extern int __cdecl lib_fseek(FILE *Stream, int Offset, int Origin) __asm__("_fseek");
extern int report_stream_failure(void) __asm__("FUN_00494560");
int __cdecl stream_seek_checked(FILE *Stream, int Offset, int Origin) __asm__("FUN_004928b0");

int __cdecl stream_seek_checked(FILE *Stream, int Offset, int Origin)
{
  int result; // eax

  flush_stream(Stream);
  lib_clearerr(Stream);
  result = lib_fseek(Stream, Offset, Origin);
  if ( result )
    return report_stream_failure();
  return result;
}
