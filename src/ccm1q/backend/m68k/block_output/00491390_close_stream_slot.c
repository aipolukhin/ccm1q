/* 00491390 close_stream_slot (READ: closes the stream of a slot (stream_close_checked) and clears it) */
#include "ccm1q_raw.h"
extern int __cdecl stream_close_checked(FILE *Stream) __asm__("FUN_004913d0");
int __cdecl close_stream_slot(int *slot) __asm__("FUN_00491390");

int __cdecl close_stream_slot(int *slot)
{
  int result; // eax
  FILE *Stream; // [esp+Ch] [ebp-4h]

  result = *slot;
  Stream = (FILE *)*slot;
  if ( *slot )
  {
    *slot = 0;
    return stream_close_checked(Stream);
  }
  return result;
}
