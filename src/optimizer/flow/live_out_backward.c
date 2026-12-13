#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int __cdecl live_out_backward(SdsSourceFlowBlock *block);

unsigned int __cdecl live_out_backward(SdsSourceFlowBlock *block)
{
  SdsSourceStatement *statement;
  int at_block_end;

  at_block_end = 1;
  for ( statement = block->statement_tail; statement; statement = statement->previous )
  {
    if ( !statement->live_out )
    {
      statement->live_in = bv_new(membership_set_bits, 0);
      statement->live_out = bv_new(membership_set_bits, 0);
    }
    if ( at_block_end )
      bv_cpy(statement->live_out, block->live_out);
    else
      bv_cpy(statement->live_out, statement->next->live_in);
    at_block_end = 0;
    bv_cpy(statement->live_in, statement->live_out);
    bv_sub(statement->live_in, statement->live_kill);
    bv_or(statement->live_in, statement->live_gen);
  }
  return 0;
}
