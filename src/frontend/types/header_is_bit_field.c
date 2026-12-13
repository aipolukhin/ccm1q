#include "compiler_abi.h"

int header_is_bit_field(unsigned char *header_bytes)
{
  return !header_bytes[1] && (*header_bytes & 0xF) == 0xB;
}
