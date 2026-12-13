#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_rd_repair_block_seq[];
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern int __cdecl ccm_template_error(char *Source);
extern char str_rd_repair_block[];
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
int __cdecl rd_repair_block(int block_address);

int __cdecl rd_repair_block(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  int result;
  SdsBitmapChunk *definitions_seen;
  SdsSourceStatement *statement;
  SdsBitmapChunk *early_uses;

  result = compiler_options.track_scope_lifetimes;
  if ( compiler_options.track_scope_lifetimes )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_rd_repair_block_seq, block->block_number);
    if ( block->generated_definitions )
    {
      bv_clear(block->generated_definitions);
      bv_clear(block->killed_definitions);
    }
    else
    {
      ccm_template_error(str_rd_repair_block);
    }
    definitions_seen = bv_new(definition_set_bits, 0);
    early_uses = bv_new(definition_set_bits, 0);
    /* Visit statements backward and subtract definitions already seen from each use mask. */
    for ( statement = block->statement_tail; statement; statement = statement->previous )
    {
      bv_or(definitions_seen, statement->killed_definitions);
      bv_cpy(early_uses, statement->generated_definitions);
      bv_sub(early_uses, definitions_seen);
      bv_or(block->generated_definitions, early_uses);
      bv_or(block->killed_definitions, statement->generated_definitions);
      bv_or(block->killed_definitions, statement->killed_definitions);
    }
    bv_sub(block->killed_definitions, *(const SdsBitmapChunk **)(block_address + 108));
    return free_bitmap(definitions_seen);
  }
  return result;
}
