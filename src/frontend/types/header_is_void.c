#include "compiler_abi.h"

int header_is_void(unsigned char *header_bytes)
{
  return !header_bytes[1] && (*header_bytes & 0xF) == 1;
}
