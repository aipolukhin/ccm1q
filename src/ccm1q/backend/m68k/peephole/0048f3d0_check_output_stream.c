/* 0048f3d0 check_output_stream (READ: after an output call: a stream whose flags hold 0x20 (the runtime's error bit) goes to the runtime's error handler (00494560)) */
#include "ccm1q_raw.h"
extern int report_stream_failure(void) __asm__("FUN_00494560");
int __cdecl check_output_stream(int stream) __asm__("FUN_0048f3d0");

int __cdecl check_output_stream(int stream)
{
  int result; // eax

  result = stream;
  if ( (*(_BYTE *)(stream + 12) & 0x20) != 0 )
    return report_stream_failure();
  return result;
}
