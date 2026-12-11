/* 004885fc cxx_encode_formal_byte_count (READ: IDA. Encodes the formal parameter byte count with the descriptor tag bits.) */
#include "ccm1q_raw.h"
extern char opt_3b __asm__("DAT_004be67b");
int __cdecl cxx_encode_formal_byte_count(int byte_count) __asm__("FUN_004885fc");

int __cdecl cxx_encode_formal_byte_count(int byte_count)
{
  if ( opt_3b )
    return (4 * byte_count) & 0x1FFFC | 3;
  else
    return 1;
}
