#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "memory_options.h"
#include "statement_allocation.h"

unsigned int reset_analysis_state(void);
extern SdsBasicBlock *unit_block;
SdsAction *init_block_tail(int);
int vfree(char *, unsigned int);
extern SdsVirtualPool *block_part_pool;
extern SdsVirtualPool *action_part_pool;
extern SdsVirtualPool *index_pool;
extern SdsVirtualPool *assignment_pool;
extern SdsVirtualPool *predecessor_pool;
extern SdsVirtualPool *bitmap_pool;
extern SdsVirtualPool *loop_pool;
extern SdsVirtualPool *member_pool;
extern SdsVirtualPool *ccm_owner_pool;
extern SdsVirtualPool *object_reference_pool;
void __stdcall reset_state(void);
void reset_pred_chunk_free_list(void);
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
        current_block = (SdsSourceFlowBlock *)unit_block;
      }
    }
    else if ( unit_block->next == resume_block )
    {
      vfree((char *)block_part_pool, (unsigned int)resume_block);
      if ( action_part_pool != block_part_pool )
        vfree((char *)action_part_pool, 0);
      if ( block_part_pool != index_pool )
        vfree((char *)index_pool, 0);
      if ( block_part_pool != assignment_pool )
        vfree((char *)assignment_pool, 0);
      vfree((char *)predecessor_pool, 0);
      vfree((char *)bitmap_pool, 0);
      vfree((char *)loop_pool, 0);
      vfree((char *)member_pool, 0);
      vfree((char *)ccm_owner_pool, 0);
      vfree((char *)object_reference_pool, 0);
      reset_state();
      reset_pred_chunk_free_list();
      init_block_tail((int)unit_block);
      current_block = (SdsSourceFlowBlock *)unit_block;
      unit_block->next = 0;
      statement_allocation_chunks = NULL;
    }
    else
    {
      for ( predecessor = unit_block; predecessor && resume_block != predecessor->next; predecessor = predecessor->next )
        ;
      if ( !predecessor )
        ccm_template_error(str_initgen);
      current_block = (SdsSourceFlowBlock *)predecessor;
      predecessor->next = 0;
    }
  }
  else
  {
    new_unit_block = new_block();
    unit_block = (SdsBasicBlock *)new_unit_block;
    ((SdsSourceFlowBlock *)new_unit_block)->flags |= SDS_BLOCK_ENDED;
    ((SdsSourceFlowBlock *)new_unit_block)->first_statement = 0;
    ((SdsSourceFlowBlock *)new_unit_block)->statement_tail = 0;
    current_block = (SdsSourceFlowBlock *)unit_block;
  }
  reset_listing_action_state();
  reuse_reset_result = reuse_entries_clear(1);
  shift_registers = 0;
  return reuse_reset_result;
}
