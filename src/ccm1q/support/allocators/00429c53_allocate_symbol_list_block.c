/* 00429c53 allocate_symbol_list_block (READ: IDA. Allocates the 72-byte block used by symbol lists with 16 pointer slots.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl bufd_ptrs(char *, short) __asm__("FUN_0048ed0d");
extern char *saved_token_pool __asm__("DAT_004a2b34");
SdsNameListBlock **__cdecl allocate_symbol_list_block(SdsNameListBlock **block_out) __asm__("FUN_00429c53");

SdsNameListBlock **__cdecl allocate_symbol_list_block(SdsNameListBlock **block_out)
{
  *block_out = (SdsNameListBlock *)bufd_ptrs(saved_token_pool, sizeof **block_out + 16 * sizeof (*block_out)->records[0]);
  return block_out;
}
