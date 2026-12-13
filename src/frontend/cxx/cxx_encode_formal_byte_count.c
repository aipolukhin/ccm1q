/* Encodes the formal parameter byte count with the descriptor tag bits. */
#include "compiler_abi.h"
#include "options_file.h"
int __cdecl cxx_encode_formal_byte_count(int byte_count);

int __cdecl cxx_encode_formal_byte_count(int byte_count)
{
  if ( compiler_options.encode_formal_argument_sizes )
    return (4 * byte_count) & 0x1FFFC | 3;
  else
    return 1;
}
