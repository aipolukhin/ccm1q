#include "compiler_abi.h"
#include "statement_allocation.h"

unsigned int reset_analysis_state(void);
extern SdsBasicBlock *unit_block;
SdsAction *init_block_tail(int);
extern int current_block;
int vfree(char *, unsigned int);
extern void *ccm1q_ref_block_part_pool;
extern void *ccm1q_ref_action_part_pool;
extern void *ccm1q_ref_pool;
extern void *ccm1q_ref_assignment_pool;
extern void *ccm1q_ref_predecessor_pool;
extern void *bitmap_pool;
extern void *ccm1q_ref_loop_pool;
extern void *ccm1q_ref_member_pool;
extern void *ccm_owner_pool;
extern void *ccm1q_ref_object_reference_pool;
void __stdcall reset_state(void);
int reset_pred_chunk_free_list(void);
int ccm_template_error(char *Source);
extern char str_initgen[];
int new_block(void);
void reset_listing_action_state(void);
int reuse_entries_clear(int);
extern char shift_registers;
int init_generation(struct SdsBasicBlock *resume_block)
{
  int new_unit_block;
  int reuse_reset_result;
  SdsBasicBlock *predecessor;

  reset_analysis_state();
  if ( resume_block )
  {
    if ( unit_block == resume_block )
    {
      if ( !unit_block->next )
      {
        unit_block->target_block = 0;
        init_block_tail((int)unit_block);
        current_block = (int)unit_block;
      }
    }
    else if ( unit_block->next == resume_block )
    {
      vfree((char *)ccm1q_ref_block_part_pool, (unsigned int)resume_block);
      if ( ccm1q_ref_action_part_pool != ccm1q_ref_block_part_pool )
        vfree((char *)ccm1q_ref_action_part_pool, 0);
      if ( ccm1q_ref_block_part_pool != ccm1q_ref_pool )
        vfree((char *)ccm1q_ref_pool, 0);
      if ( ccm1q_ref_block_part_pool != ccm1q_ref_assignment_pool )
        vfree((char *)ccm1q_ref_assignment_pool, 0);
      vfree((char *)ccm1q_ref_predecessor_pool, 0);
      vfree((char *)bitmap_pool, 0);
      vfree((char *)ccm1q_ref_loop_pool, 0);
      vfree((char *)ccm1q_ref_member_pool, 0);
      vfree((char *)ccm_owner_pool, 0);
      vfree((char *)ccm1q_ref_object_reference_pool, 0);
      reset_state();
      reset_pred_chunk_free_list();
      init_block_tail((int)unit_block);
      current_block = (int)unit_block;
      unit_block->next = 0;
      statement_allocation_chunks = NULL;
    }
    else
    {
      for ( predecessor = unit_block; predecessor && resume_block != predecessor->next; predecessor = predecessor->next )
        ;
      if ( !predecessor )
        ccm_template_error(str_initgen);
      current_block = (int)predecessor;
      predecessor->next = 0;
    }
  }
  else
  {
    new_unit_block = new_block();
    unit_block = (SdsBasicBlock *)new_unit_block;
    *(unsigned int *)(new_unit_block + 4) |= 8u;
    *(unsigned int *)(new_unit_block + 24) = 0;
    *(unsigned int *)(new_unit_block + 28) = 0;
    current_block = (int)unit_block;
  }
  reset_listing_action_state();
  reuse_reset_result = reuse_entries_clear(1);
  shift_registers = 0;
  return reuse_reset_result;
}
