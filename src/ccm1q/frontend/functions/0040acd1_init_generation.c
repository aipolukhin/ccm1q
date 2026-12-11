/* 0040acd1 init_generation (READ: string initgen: the analysis state reset; no block a new first block (DAT_004bd670), the first block its tail anew when alone, the second the pools freed back (vfree) and the list cut to the first, a later one the list cut before it; the current block the last kept; clear_globals_70b8, reuse_entries_clear(1), shift_registers 0) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl reset_analysis_state() __asm__("FUN_004492f0");
extern SdsCompilerBlockCandidate *unit_block __asm__("DAT_004bd670");
extern SdsCompilerActionCandidate *__cdecl init_block_tail(int) __asm__("FUN_004078ef");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
extern void *ccm1q_ref_004a2b40 __asm__("DAT_004a2b40");
extern void *ccm1q_ref_004a2b5c __asm__("DAT_004a2b5c");
extern void *ccm1q_ref_004a2b3c __asm__("DAT_004a2b3c");
extern void *ccm1q_ref_004a2b4c __asm__("DAT_004a2b4c");
extern void *ccm1q_ref_004a2b44 __asm__("DAT_004a2b44");
extern void *ccm1q_ref_004a2b48 __asm__("DAT_004a2b48");
extern void *ccm_owner_pool __asm__("DAT_004a2b50");
extern void *ccm1q_ref_004a2b54 __asm__("DAT_004a2b54");
extern int reset_state(void) __asm__("FUN_004617f0");
extern int reset_pred_chunk_free_list(void) __asm__("FUN_0046a200");
extern int ccm1q_index_chunks __asm__("DAT_004bd668");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_initgen[] __asm__("s_initgen_004a1990");
extern int new_block() __asm__("FUN_004079d5");
extern void clear_globals_70b8() __asm__("FUN_004078d0");
extern int __cdecl reuse_entries_clear(int) __asm__("FUN_004837e2");
extern char shift_registers __asm__("DAT_004bd6a0");
int __cdecl init_generation(struct SdsCompilerBlockCandidate *resume_block) __asm__("FUN_0040acd1");

int __cdecl init_generation(struct SdsCompilerBlockCandidate *resume_block)
{
  int new_unit_block; // eax
  int reuse_reset_result; // eax
  SdsCompilerBlockCandidate *predecessor; // [esp+10h] [ebp-10h]

  reset_analysis_state();
  if ( resume_block )
  {
    if ( unit_block == resume_block )
    {
      if ( !unit_block->next )
      {
        unit_block->target_block_28 = nullptr;
        init_block_tail((int)unit_block);
        current_block = (int)unit_block;
      }
    }
    else if ( unit_block->next == resume_block )
    {
      vfree((char *)ccm1q_ref_004a2b30, (unsigned int)resume_block);
      if ( ccm1q_ref_004a2b38 != ccm1q_ref_004a2b30 )
        vfree((char *)ccm1q_ref_004a2b38, 0);
      if ( ccm1q_ref_004a2b30 != ccm1q_ref_004a2b40 )
        vfree((char *)ccm1q_ref_004a2b40, 0);
      if ( ccm1q_ref_004a2b30 != ccm1q_ref_004a2b5c )
        vfree((char *)ccm1q_ref_004a2b5c, 0);
      vfree((char *)ccm1q_ref_004a2b3c, 0);
      vfree((char *)ccm1q_ref_004a2b4c, 0);
      vfree((char *)ccm1q_ref_004a2b44, 0);
      vfree((char *)ccm1q_ref_004a2b48, 0);
      vfree((char *)ccm_owner_pool, 0);
      vfree((char *)ccm1q_ref_004a2b54, 0);
      reset_state();
      reset_pred_chunk_free_list();
      init_block_tail((int)unit_block);
      current_block = (int)unit_block;
      unit_block->next = nullptr;
      ccm1q_index_chunks = 0;
    }
    else
    {
      for ( predecessor = unit_block; predecessor && resume_block != predecessor->next; predecessor = predecessor->next )
        ;
      if ( !predecessor )
        ccm_template_error(str_initgen);
      current_block = (int)predecessor;
      predecessor->next = nullptr;
    }
  }
  else
  {
    new_unit_block = new_block();
    unit_block = (SdsCompilerBlockCandidate *)new_unit_block;
    *(_DWORD *)(new_unit_block + 4) |= 8u;
    *(_DWORD *)(new_unit_block + 24) = 0;
    *(_DWORD *)(new_unit_block + 28) = 0;
    current_block = (int)unit_block;
  }
  clear_globals_70b8();
  reuse_reset_result = reuse_entries_clear(1);
  shift_registers = 0;
  return reuse_reset_result;
}
