/* 004913d0 stream_close_checked (READ: clearerr, fclose (00498b60), its error handler) */
#include "ccm1q_raw.h"
extern void __cdecl lib_clearerr(FILE *Stream) __asm__("_clearerr");
extern int __cdecl ccm1q_ref_00498b60(FILE *Stream) __asm__("FUN_00498b60");
extern int report_stream_failure(void) __asm__("FUN_00494560");
int __cdecl stream_close_checked(FILE *Stream) __asm__("FUN_004913d0");

int __cdecl stream_close_checked(FILE *Stream)
{
  int result; // eax

  lib_clearerr(Stream);
  result = ccm1q_ref_00498b60(Stream);
  if ( result )
    return report_stream_failure();
  return result;
}
