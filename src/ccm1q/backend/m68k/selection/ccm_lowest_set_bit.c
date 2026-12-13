/* Return the bit index, or -1 for an empty word. */
#include "compiler_abi.h"
int __cdecl ccm_lowest_set_bit(int bits);

int __cdecl ccm_lowest_set_bit(int bits)
{
  return __builtin_ffs(bits) - 1;
}
