/* 0046d3fd rd_repair_block (BINARY_PREFIX: strings RD_repair_block - ...) */
#include "ccm1q_raw.h"
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_rd_repair_block_seq[] __asm__("s_RD_repair_block:_seq:_%ld_004acb2c");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_rd_repair_block[] __asm__("s_rd_repair_block_004acb48");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
int __cdecl rd_repair_block(int block_address) __asm__("FUN_0046d3fd");

int __cdecl rd_repair_block(int block_address)
{
  SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
  int result; // eax
  SdsBitmapChunkCandidate *definitions_seen; // [esp+14h] [ebp-Ch]
  SdsSourceStatementCandidate *statement; // [esp+18h] [ebp-8h]
  SdsBitmapChunkCandidate *early_uses; // [esp+1Ch] [ebp-4h]

  result = opt_30_scope_lifetimes;
  if ( opt_30_scope_lifetimes )
  {
    if ( opt_5b_function_dump )
      lib_printf(str_rd_repair_block_seq, block->sequence_number_38);
    if ( block->record_mask_6c )
    {
      bv_clear(block->record_mask_6c);
      bv_clear(block->record_mask_70);
    }
    else
    {
      ccm_template_error(str_rd_repair_block);
    }
    definitions_seen = bv_new(definition_set_bits, 0);
    early_uses = bv_new(definition_set_bits, 0);
    /* Visit statements backward and subtract definitions already seen from each use mask. */
    for ( statement = block->last_statement_or_phase_pointer_1c; statement; statement = statement->previous_08 )
    {
      bv_or(definitions_seen, statement->local_record_mask_2c);
      bv_cpy(early_uses, statement->local_record_mask_28);
      bv_sub(early_uses, definitions_seen);
      bv_or(block->record_mask_6c, early_uses);
      bv_or(block->record_mask_70, statement->local_record_mask_28);
      bv_or(block->record_mask_70, statement->local_record_mask_2c);
    }
    bv_sub(block->record_mask_70, *(const SdsBitmapChunkCandidate **)(block_address + 108));
    return free_bitmap(definitions_seen);
  }
  return result;
}
