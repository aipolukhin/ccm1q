/* Allocates the requested 32-bit byte count, narrowed by the pool allocator in the token storage pool and returns the output slot address. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *saved_token_pool;
char **allocate_saved_token_text(char **text_out, unsigned int bytes)
{
  *text_out = (char *)bufd_ptrs(saved_token_pool, (short)bytes);
  return text_out;
}
