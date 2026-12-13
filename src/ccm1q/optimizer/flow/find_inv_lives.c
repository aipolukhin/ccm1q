#include "compiler_abi.h"
extern SdsSourceScopeOwner *scope_owner_list;
extern SdsSourceFlowBlock *__cdecl push_worklist_block(SdsSourceFlowBlock *head, SdsSourceFlowBlock *block);
extern SdsSourceFlowBlock *__cdecl common_relation_ancestor(SdsSourceFlowBlock *first, SdsSourceFlowBlock *second);
extern SdsSourceStatement *__cdecl first_statement_with_use(SdsSourceFlowBlock *block, void *owner_identity);
extern void __cdecl add_acts(SdsSourceScopeOwner *owner, SdsSourceStatement *first, SdsSourceStatement *inclusive_last);
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_inv_lives_yyy[];
extern char str_find_inv_lives_yyy_3[];
extern SdsSourceStatement *__cdecl last_statement_with_use(SdsSourceFlowBlock *block, void *owner_identity);
void __cdecl find_inv_lives(SdsSourceFlowBlock *first_block);

void __cdecl find_inv_lives(SdsSourceFlowBlock *first_block)
{
  SdsSourceStatement *last_used;
  SdsSourceStatement *last_use;
  unsigned int flag_class;
  SdsSourceStatement *first_use;
  SdsSourceStatement *first_used;
  SdsSourceStatement *last_statement;
  SdsSourceStatement *first_statement;
  SdsSourceFlowBlock *predecessor;
  unsigned short pred_index;
  SdsSourceNeighborChunk *pred_chunk;
  SdsSourceFlowBlock *raised_up;
  SdsSourceFlowBlock *raised;
  SdsSourceFlowBlock *flag_block;
  SdsSourceFlowBlock *work_block;
  SdsSourceFlowBlock *acts_block;
  SdsSourceFlowBlock *ancestor;
  SdsSourceFlowBlock *worklist;
  SdsSourceScopeOwner *scope_owner;

  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    ancestor = 0;
    worklist = 0;
    for ( flag_block = first_block; flag_block; flag_block = flag_block->next )
    {
      flag_block->flags &= 0xFFFF0FFF;
      if ( first_statement_with_use(flag_block, scope_owner) )
      {
        flag_block->flags |= 0x1000u;
        worklist = push_worklist_block(worklist, flag_block);
        if ( ancestor )
          ancestor = common_relation_ancestor(ancestor, flag_block);
        else
          ancestor = flag_block;
      }
    }
    if ( ancestor )
    {
      for ( raised = ancestor; (int)raised->weight_or_dominator_rank > 0; raised = ancestor )
      {
        raised_up = raised->immediate_dominator;
        if ( !raised_up || ancestor == raised_up )
          break;
        ancestor = raised->immediate_dominator;
      }
      ancestor->flags |= 0x8000u;
      while ( worklist )
      {
        work_block = worklist;
        worklist = worklist->worklist_next;
        if ( (work_block->flags & 0x8000) == 0 )
        {
          for ( pred_chunk = work_block->neighbor_chunks; pred_chunk; pred_chunk = pred_chunk->next )
          {
            for ( pred_index = 0; pred_chunk->count > (int)pred_index; ++pred_index )
            {
              predecessor = *(&pred_chunk->first_neighbor + pred_index);
              predecessor->flags |= 0x4000u;
              if ( (predecessor->flags & 0x2000) == 0 )
                worklist = push_worklist_block(worklist, predecessor);
            }
          }
        }
      }
      for ( acts_block = first_block; acts_block; acts_block = acts_block->next )
      {
        flag_class = acts_block->flags & 0xD000;
        if ( flag_class > 0x1000 )
        {
          if ( flag_class > 0x5000 )
          {
            if ( flag_class > 0x9000 )
            {
              if ( flag_class == 49152 )
              {
                last_statement = acts_block->statement_tail;
                scope_owner->location_event_index = last_statement->statement_index;
                add_acts(scope_owner, last_statement, last_statement);
              }
              else if ( flag_class == 53248 )
              {
                first_use = first_statement_with_use(acts_block, scope_owner);
                if ( !first_use )
                  ccm_template_error(str_find_inv_lives_yyy);
                scope_owner->location_event_index = first_use->statement_index;
                add_acts(scope_owner, first_use, acts_block->statement_tail);
              }
            }
            else if ( flag_class == 36864 )
            {
              first_used = first_statement_with_use(acts_block, scope_owner);
              if ( !first_used )
                ccm_template_error(str_find_inv_lives_yyy_3);
              scope_owner->location_event_index = first_used->statement_index;
              last_used = last_statement_with_use(acts_block, scope_owner);
              add_acts(scope_owner, first_used, last_used);
            }
            else if ( flag_class == 0x8000 )
            {
              first_statement = acts_block->first_statement;
              scope_owner->location_event_index = first_statement->statement_index;
              add_acts(scope_owner, first_statement, acts_block->statement_tail);
            }
          }
          else if ( flag_class == 20480 || flag_class == 0x4000 )
          {
            add_acts(scope_owner, acts_block->first_statement, acts_block->statement_tail);
          }
        }
        else if ( flag_class == 4096 )
        {
          last_use = last_statement_with_use(acts_block, scope_owner);
          add_acts(scope_owner, acts_block->first_statement, last_use);
        }
      }
    }
  }
}
