#include "compiler_abi.h"
#include "options_file.h"
unsigned int __cdecl padded_size_a(unsigned int logical_count);

unsigned int __cdecl padded_size_a(unsigned int logical_count)
{
  int padding_percent;

  if ( compiler_options.allocation_padding_percent )
    padding_percent = compiler_options.allocation_padding_percent;
  else
    padding_percent = 15;
  return (logical_count * (padding_percent + 100) / 0x64 + 39) & 0xFFFFFFE0;
}
