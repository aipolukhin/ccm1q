/* 00431f0b append_symbol_to_block_list (READ: IDA. Adds a symbol to a 16-entry block, reusing an incomplete block or allocating a new head block.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock **__cdecl allocate_symbol_list_block(SdsNameListBlock **) __asm__("FUN_00429c53");
SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");

SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head)
{
  SdsNameListBlock *block = *head;
  if ( block && block->count != 16 )
  {
    while ( !block->count && block->next && block->next->count < 16 )
      block = block->next;
  }
  else
  {
    allocate_symbol_list_block(&block);
    block->next = *head;
    *head = block;
    block->count = 0;
  }
  block->records[block->count++] = symbol;
  return block;
}
