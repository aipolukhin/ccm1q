/* Allocates the 72-byte block used by symbol lists with 16 pointer slots. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl bufd_ptrs(char *, short);
extern char *saved_token_pool;
SdsNameListBlock **__cdecl allocate_symbol_list_block(SdsNameListBlock **block_out);

SdsNameListBlock **__cdecl allocate_symbol_list_block(SdsNameListBlock **block_out)
{
  *block_out = (SdsNameListBlock *)bufd_ptrs(saved_token_pool, sizeof **block_out + 16 * sizeof (*block_out)->records[0]);
  return block_out;
}
