/* Allocates the requested 32-bit byte count, narrowed by the pool allocator in the token storage pool and returns the output slot address. */
#include "compiler_abi.h"
extern int __cdecl bufd_ptrs(char *, short);
extern char *saved_token_pool;
char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes);

char **__cdecl allocate_saved_token_text(char **text_out, unsigned int bytes)
{
  *text_out = (char *)bufd_ptrs(saved_token_pool, (short)bytes);
  return text_out;
}
