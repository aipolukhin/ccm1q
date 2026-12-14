/* Count leading zero bits in a nonzero word. */
#include "compiler_abi.h"
#include "host_scalar_types.h"

int leading_zero_count(unsigned int word)
{
    return word ? __builtin_clz(word) : 0;
}
