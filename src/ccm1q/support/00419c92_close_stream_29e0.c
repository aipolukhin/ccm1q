/* 00419c92 close_stream_29e0 (READ: the stream slot DAT_004a29e0 closed (close_stream_slot)) */
#include "ccm1q_raw.h"
extern FILE *__cdecl close_stream_slot(FILE **) __asm__("FUN_00491390");
extern FILE *listing_stream __asm__("DAT_004a29e0");
FILE *close_stream_29e0() __asm__("FUN_00419c92");

FILE *close_stream_29e0()
{
  return close_stream_slot(&listing_stream);
}
