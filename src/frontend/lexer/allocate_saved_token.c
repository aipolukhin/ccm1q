/* Allocates the 16-byte saved-token record in the token storage pool and returns the output slot address. */
#include "compiler_abi.h"
#include "memory_options.h"
#include "cxx_parse_state.h"

extern SdsVirtualPool *saved_token_pool;
SdsSavedToken **allocate_saved_token(SdsSavedToken **token_out)
{
  *token_out = (SdsSavedToken *)bufd_ptrs(saved_token_pool, sizeof **token_out);
  return token_out;
}
