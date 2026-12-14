#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"

extern char str_rpl_succ[];
extern char str_rpl_succ2[];
extern char str_rpl_succ3[];
extern char str_rpl_succ4[];
int rpl_succ(int block_address, int old_address, int new_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsSourceFlowBlock *old_successor = (SdsSourceFlowBlock *)old_address;
  SdsSourceFlowBlock *new_successor = (SdsSourceFlowBlock *)new_address;
  int entry_count;
  int entry_index;
  bool replaced;
  SdsSwitchCaseChunk *chunk;
  SdsSourceFlowBlock *old_target;
  SdsSourceFlowBlock *switch_target;
  SdsSourceFlowBlock *entry;

  switch ( block->branch_kind )
  {
    case SDS_BRANCH_NONE:
      return 0;
    case SDS_BRANCH_FALL_THROUGH:
      if ( block->next != new_successor )
        report_internal_error(str_rpl_succ);
      return 0;
    case SDS_BRANCH_JUMP:
    case SDS_BRANCH_RETURN_VALUE:
    case SDS_BRANCH_RETURN_MEMORY:
    case SDS_BRANCH_JUMP_WITH_CONDITION:
      old_target = block->branch_target;
      if ( old_target != old_successor && old_target != new_successor )
        report_internal_error(str_rpl_succ2);
      block->branch_target = new_successor;
      return 1;
    case SDS_BRANCH_CONDITIONAL:
      if ( block->branch_target == old_successor )
      {
        block->branch_target = new_successor;
        return 1;
      }
      else
      {
        if ( block->next == old_successor )
        {
          block->next = new_successor;
        }
        else if ( block->next != new_successor )
        {
          report_internal_error(str_rpl_succ3);
        }
        return 0;
      }
    case SDS_BRANCH_SWITCH:
      switch_target = block->branch_target;
      if ( switch_target == old_successor )
      {
        block->branch_target = new_successor;
        replaced = 1;
      }
      else
      {
        replaced = switch_target == new_successor;
      }
      for ( chunk = block->case_table->targets; chunk; chunk = chunk->next )
      {
        entry_count = chunk->count;
        for ( entry_index = 0; entry_count > entry_index; ++entry_index )
        {
          entry = chunk->entries[entry_index].target_block;
          if ( entry == old_successor )
          {
            chunk->entries[entry_index].target_block = new_successor;
            replaced = 1;
          }
          else if ( entry == new_successor )
          {
            replaced = 1;
          }
        }
      }
      if ( !replaced )
        report_internal_error(str_rpl_succ4);
      return 1;
    default:
      return 1;
  }
}
