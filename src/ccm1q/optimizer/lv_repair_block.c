#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_lv_repair_block_seq[];
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern int __cdecl ccm_template_error(char *Source);
extern char str_lv_repair_block[];
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
int __cdecl lv_repair_block(int block_address);

int __cdecl lv_repair_block(int block_address)
{
  int result;
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsSourceStatement *statement;
  SdsBitmapChunk *work_mask;
  SdsBitmapChunk *seen_definitions;
  SdsBitmapChunk *seen_uses;

  result = compiler_options.track_scope_lifetimes;
  if ( compiler_options.track_scope_lifetimes )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_lv_repair_block_seq, block->block_number);
    if ( block->live_kill )
    {
      bv_clear(block->live_kill);
      bv_clear(block->live_gen);
    }
    else
    {
      ccm_template_error(str_lv_repair_block);
    }
    seen_uses = bv_new(membership_set_bits, 0);
    seen_definitions = bv_new(membership_set_bits, 0);
    work_mask = bv_new(membership_set_bits, 0);
    for ( statement = block->first_statement; statement; statement = statement->next )
    {
      bv_or(seen_uses, statement->live_gen);
      bv_or(seen_definitions, statement->live_kill);
      bv_cpy(work_mask, statement->live_kill);
      bv_sub(work_mask, seen_uses);
      bv_or(block->live_kill, work_mask);
      bv_cpy(work_mask, statement->live_gen);
      bv_sub(work_mask, seen_definitions);
      bv_or(block->live_gen, work_mask);
    }
    /* Rewind the temporary bitmap pool to the first allocation. */
    return free_bitmap(seen_uses);
  }
  return result;
}
