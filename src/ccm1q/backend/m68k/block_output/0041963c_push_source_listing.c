/* 0041963c push_source_listing (READ: saves the listing stream position, closes it, pushes (stack, offset, counter) on DAT_004a2e24) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b71b8 __asm__("DAT_004b71b8");
extern int __cdecl lib_ftell(FILE *Stream) __asm__("_ftell");
extern FILE *source_listing_stream __asm__("DAT_004a3a4c");
extern _DWORD __cdecl close_stream_slot(FILE **) __asm__("FUN_00491390");
extern int __cdecl malloc_or_fatal(size_t Size) __asm__("FUN_004924d0");
extern int listing_stack __asm__("DAT_004a2e24");
extern int listing_last_line __asm__("DAT_004a3a48");
_DWORD *push_source_listing() __asm__("FUN_0041963c");

_DWORD *push_source_listing()
{
  _DWORD *result; // eax

  /* The parser can queue a suspension before the parent file has been opened. */
  ccm1q_ref_004b71b8 = source_listing_stream ? lib_ftell(source_listing_stream) : 0;
  close_stream_slot(&source_listing_stream);
  result = (_DWORD *)malloc_or_fatal(0xCu);
  *result = listing_stack;
  result[1] = ccm1q_ref_004b71b8;
  result[2] = listing_last_line;
  listing_stack = (int)result;
  listing_last_line = 0;
  ccm1q_ref_004b71b8 = 0;
  return result;
}
