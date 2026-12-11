/* 00456e6c lv_repair_block (BINARY_PREFIX: strings LV_repair_block - ...) */
#include "ccm1q_raw.h"
extern char opt_30_scope_lifetimes __asm__("DAT_004be670");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_lv_repair_block_seq[] __asm__("s_LV_repair_block:_seq:_%ld_004a7c90");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_lv_repair_block[] __asm__("s_lv_repair_block_004a7cac");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
int __cdecl lv_repair_block(int block_address) __asm__("FUN_00456e6c");

int __cdecl lv_repair_block(int block_address)
{
  int result; // eax
  SdsSourceFlowBlockCandidate *block = (SdsSourceFlowBlockCandidate *)block_address;
  SdsSourceStatementCandidate *statement;
  SdsBitmapChunkCandidate *work_mask; // [esp+18h] [ebp-Ch]
  SdsBitmapChunkCandidate *seen_definitions; // [esp+1Ch] [ebp-8h]
  SdsBitmapChunkCandidate *seen_uses; // [esp+20h] [ebp-4h]

  result = opt_30_scope_lifetimes;
  if ( opt_30_scope_lifetimes )
  {
    if ( opt_5b_function_dump )
      lib_printf(str_lv_repair_block_seq, block->sequence_number_38);
    if ( block->secondary_mask_80 )
    {
      bv_clear(block->secondary_mask_80);
      bv_clear(block->secondary_mask_7c);
    }
    else
    {
      ccm_template_error(str_lv_repair_block);
    }
    seen_uses = bv_new(membership_set_bits, 0);
    seen_definitions = bv_new(membership_set_bits, 0);
    work_mask = bv_new(membership_set_bits, 0);
    for ( statement = block->statement_head_18; statement; statement = statement->next_04 )
    {
      bv_or(seen_uses, statement->secondary_mask_38);
      bv_or(seen_definitions, statement->secondary_mask_3c);
      bv_cpy(work_mask, statement->secondary_mask_3c);
      bv_sub(work_mask, seen_uses);
      bv_or(block->secondary_mask_80, work_mask);
      bv_cpy(work_mask, statement->secondary_mask_38);
      bv_sub(work_mask, seen_definitions);
      bv_or(block->secondary_mask_7c, work_mask);
    }
    /* Rewind the temporary bitmap pool to the first allocation. */
    return free_bitmap(seen_uses);
  }
  return result;
}
