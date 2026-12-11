/* 004508b0 find_inv_lives (BINARY_PREFIX: strings find_inv_lives - ...) */
#include "ccm1q_raw.h"
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern SdsSourceFlowBlockCandidate *__cdecl push_worklist_block(SdsSourceFlowBlockCandidate *head, SdsSourceFlowBlockCandidate *block) __asm__("FUN_00450da9");
extern SdsSourceFlowBlockCandidate *__cdecl common_relation_ancestor(SdsSourceFlowBlockCandidate *first, SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a807");
extern SdsSourceStatementCandidate *__cdecl first_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity) __asm__("FUN_00450ce9");
extern void __cdecl add_acts(SdsSourceScopeOwnerCandidate *owner, SdsSourceStatementCandidate *first, SdsSourceStatementCandidate *inclusive_last) __asm__("FUN_00450ddb");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_inv_lives_yyy_004a78b8[] __asm__("s_find_inv_lives_-_YYY_004a78b8");
extern char str_find_inv_lives_yyy_004a78d0[] __asm__("s_find_inv_lives_-_YYY_004a78d0");
extern SdsSourceStatementCandidate *__cdecl last_statement_with_use(SdsSourceFlowBlockCandidate *block, void *owner_identity) __asm__("FUN_00450d49");
void __cdecl find_inv_lives(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_004508b0");

void __cdecl find_inv_lives(SdsSourceFlowBlockCandidate *first_block)
{
  SdsSourceStatementCandidate *last_used; // eax
  SdsSourceStatementCandidate *last_use; // eax
  unsigned int flag_class; // [esp+Ch] [ebp-3Ch]
  SdsSourceStatementCandidate *first_use; // [esp+14h] [ebp-34h]
  SdsSourceStatementCandidate *first_used; // [esp+14h] [ebp-34h]
  SdsSourceStatementCandidate *last_statement; // [esp+14h] [ebp-34h]
  SdsSourceStatementCandidate *first_statement; // [esp+14h] [ebp-34h]
  SdsSourceFlowBlockCandidate *predecessor; // [esp+1Ch] [ebp-2Ch]
  unsigned __int16 pred_index; // [esp+20h] [ebp-28h]
  SdsSourceNeighborChunkCandidate *pred_chunk; // [esp+24h] [ebp-24h]
  SdsSourceFlowBlockCandidate *raised_up; // [esp+2Ch] [ebp-1Ch]
  SdsSourceFlowBlockCandidate *raised; // [esp+30h] [ebp-18h]
  SdsSourceFlowBlockCandidate *flag_block; // [esp+38h] [ebp-10h]
  SdsSourceFlowBlockCandidate *work_block; // [esp+38h] [ebp-10h]
  SdsSourceFlowBlockCandidate *acts_block; // [esp+38h] [ebp-10h]
  SdsSourceFlowBlockCandidate *ancestor; // [esp+3Ch] [ebp-Ch]
  SdsSourceFlowBlockCandidate *worklist; // [esp+40h] [ebp-8h]
  SdsSourceScopeOwnerCandidate *scope_owner; // [esp+44h] [ebp-4h]

  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list_00 )
  {
    ancestor = nullptr;
    worklist = nullptr;
    for ( flag_block = first_block; flag_block; flag_block = flag_block->next )
    {
      flag_block->flags_04 &= 0xFFFF0FFF;
      if ( first_statement_with_use(flag_block, scope_owner) )
      {
        flag_block->flags_04 |= 0x1000u;
        worklist = push_worklist_block(worklist, flag_block);
        if ( ancestor )
          ancestor = common_relation_ancestor(ancestor, flag_block);
        else
          ancestor = flag_block;
      }
    }
    if ( ancestor )
    {
      for ( raised = ancestor; (int)raised->weighted_count_or_ancestor_rank_8c > 0; raised = ancestor )
      {
        raised_up = raised->ancestor_4c;
        if ( !raised_up || ancestor == raised_up )
          break;
        ancestor = raised->ancestor_4c;
      }
      ancestor->flags_04 |= 0x8000u;
      while ( worklist )
      {
        work_block = worklist;
        worklist = worklist->worklist_next_84;
        if ( (work_block->flags_04 & 0x8000) == 0 )
        {
          for ( pred_chunk = work_block->neighbor_chunks_60; pred_chunk; pred_chunk = pred_chunk->next )
          {
            for ( pred_index = 0; pred_chunk->count > (int)pred_index; ++pred_index )
            {
              predecessor = *(&pred_chunk->first_neighbor_08 + pred_index);
              predecessor->flags_04 |= 0x4000u;
              if ( (predecessor->flags_04 & 0x2000) == 0 )
                worklist = push_worklist_block(worklist, predecessor);
            }
          }
        }
      }
      for ( acts_block = first_block; acts_block; acts_block = acts_block->next )
      {
        flag_class = acts_block->flags_04 & 0xD000;
        if ( flag_class > 0x1000 )
        {
          if ( flag_class > 0x5000 )
          {
            if ( flag_class > 0x9000 )
            {
              if ( flag_class == 49152 )
              {
                last_statement = acts_block->last_statement_or_phase_pointer_1c;
                scope_owner->location_event_index_18 = last_statement->statement_index_18;
                add_acts(scope_owner, last_statement, last_statement);
              }
              else if ( flag_class == 53248 )
              {
                first_use = first_statement_with_use(acts_block, scope_owner);
                if ( !first_use )
                  ccm_template_error(str_find_inv_lives_yyy_004a78b8);
                scope_owner->location_event_index_18 = first_use->statement_index_18;
                add_acts(scope_owner, first_use, acts_block->last_statement_or_phase_pointer_1c);
              }
            }
            else if ( flag_class == 36864 )
            {
              first_used = first_statement_with_use(acts_block, scope_owner);
              if ( !first_used )
                ccm_template_error(str_find_inv_lives_yyy_004a78d0);
              scope_owner->location_event_index_18 = first_used->statement_index_18;
              last_used = last_statement_with_use(acts_block, scope_owner);
              add_acts(scope_owner, first_used, last_used);
            }
            else if ( flag_class == 0x8000 )
            {
              first_statement = acts_block->statement_head_18;
              scope_owner->location_event_index_18 = first_statement->statement_index_18;
              add_acts(scope_owner, first_statement, acts_block->last_statement_or_phase_pointer_1c);
            }
          }
          else if ( flag_class == 20480 || flag_class == 0x4000 )
          {
            add_acts(scope_owner, acts_block->statement_head_18, acts_block->last_statement_or_phase_pointer_1c);
          }
        }
        else if ( flag_class == 4096 )
        {
          last_use = last_statement_with_use(acts_block, scope_owner);
          add_acts(scope_owner, acts_block->statement_head_18, last_use);
        }
      }
    }
  }
}
