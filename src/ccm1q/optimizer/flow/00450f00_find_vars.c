/* 00450f00 find_vars (BINARY_PREFIX: strings find_vars - ...; READ: each statement's live owners' records and-ed with the owner's merged into its binding (merge_record_binding) or the use bound (bind_use_life); the not-live used ones by the use's records or statement_binding; set_objref_life) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern SdsSourceRewriteUseCandidate *__cdecl bind_use_life(_DWORD *context_handle, SdsSourceScopeOwnerCandidate *owner_identity) __asm__("FUN_004516b0");
extern int __cdecl bv_and_any(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_00410f74");
extern SdsSourceBindingCandidate *__cdecl merge_record_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index, const SdsBitmapChunkCandidate *incoming_owner_mask) __asm__("FUN_00451317");
extern SdsSourceBindingCandidate *__cdecl set_objref_life(void *context, void *owner_identity, SdsSourceBindingCandidate *selected_binding) __asm__("FUN_0045164b");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_find_vars_addflag[] __asm__("s_find_vars_-_addflag_004a7920");
extern SdsSourceRewriteUseCandidate *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing) __asm__("FUN_00461805");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern SdsSourceBindingCandidate *__cdecl statement_binding(SdsSourceScopeOwnerCandidate *owner, unsigned int statement_index) __asm__("FUN_0045154a");
void __cdecl find_vars(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00450f00");

void __cdecl find_vars(SdsSourceFlowBlockCandidate *first_block)
{
  SdsSourceBindingCandidate *own_binding; // [esp+10h] [ebp-4Ch]
  int index_at; // [esp+14h] [ebp-48h]
  int index_count; // [esp+18h] [ebp-44h]
  SdsSourceBindingCandidate *indexed_binding; // [esp+1Ch] [ebp-40h]
  struct SdsSourceOwnerIndexChunkCandidate *index_chunk; // [esp+20h] [ebp-3Ch]
  SdsSourceBindingCandidate *masked_binding; // [esp+24h] [ebp-38h]
  SdsSourceRewriteUseCandidate *owner_use; // [esp+2Ch] [ebp-30h]
  char live_records; // [esp+30h] [ebp-2Ch]
  SdsSourceBindingCandidate *source_binding; // [esp+34h] [ebp-28h]
  SdsSourceBindingCandidate *destination_binding; // [esp+34h] [ebp-28h]
  BOOL live_out; // [esp+38h] [ebp-24h]
  BOOL live_in; // [esp+3Ch] [ebp-20h]
  SdsSourceScopeOwnerCandidate *owner_entry; // [esp+40h] [ebp-1Ch]
  SdsSourceStatementCandidate *statement_entry; // [esp+48h] [ebp-14h]
  SdsBitmapChunkCandidate *destination; // [esp+54h] [ebp-8h]
  SdsBitmapChunkCandidate *source; // [esp+58h] [ebp-4h]

  destination = bv_new(definition_set_bits, 0);
  source = bv_new(definition_set_bits, 0);
  while ( first_block )
  {
    for ( statement_entry = first_block->statement_head_18; statement_entry; statement_entry = statement_entry->next_04 )
    {
      for ( owner_entry = scope_owner_list; owner_entry; owner_entry = owner_entry->next_in_source_owner_list_00 )
      {
        if ( owner_entry->membership_index_20 != -1 )
        {
          live_in = bv_test(&statement_entry->owner_membership_30->next, owner_entry->membership_index_20);
          live_out = bv_test(&statement_entry->owner_membership_34->next, owner_entry->membership_index_20);
          if ( live_in || live_out )
          {
            live_records = 0;
            if ( live_in )
            {
              bv_cpy(destination, statement_entry->related_record_mask_20);
              if ( owner_entry->related_record_mask_54
                && bv_and_any(destination, owner_entry->related_record_mask_54) )
              {
                live_records = 1;
              }
              else
              {
                bind_use_life(statement_entry, owner_entry);
              }
            }
            if ( live_out )
            {
              bv_cpy(source, statement_entry->related_record_mask_24);
              if ( owner_entry->related_record_mask_54 && bv_and_any(source, owner_entry->related_record_mask_54) )
                live_records += 2;
              else
                bind_use_life(statement_entry, owner_entry);
            }
            switch ( live_records )
            {
              case 0:
                continue;
              case 1:
                goto LABEL_24;
              case 2:
                source_binding = merge_record_binding(owner_entry, statement_entry->statement_index_18, source);
                set_objref_life(statement_entry, owner_entry, source_binding);
                break;
              case 3:
                bv_or(destination, source);
LABEL_24:
                destination_binding = merge_record_binding(owner_entry, statement_entry->statement_index_18, destination);
                set_objref_life(statement_entry, owner_entry, destination_binding);
                break;
              default:
                ccm_template_error(str_find_vars_addflag);
                break;
            }
          }
          else
          {
            owner_use = find_rewrite_use(statement_entry, owner_entry, 0);
            if ( owner_use )
            {
              bv_cpy(destination, statement_entry->related_record_mask_24);
              if ( owner_entry->related_record_mask_54
                && bv_and_any(destination, owner_entry->related_record_mask_54) )
              {
                masked_binding = merge_record_binding(owner_entry, statement_entry->statement_index_18, destination);
                set_objref_life(statement_entry, owner_entry, masked_binding);
              }
              else if ( owner_use->routing_flag_21 && owner_use->routing_flag_20 && owner_use->routing_flag_22 )
              {
                for ( index_chunk = owner_use->record_indices_1c; index_chunk; index_chunk = index_chunk->next )
                {
                  index_count = index_chunk->count;
                  for ( index_at = 0; index_at < index_count; ++index_at )
                    bv_set(destination, *(&index_chunk->first_owner_index_08 + index_at), 1);
                }
                indexed_binding = merge_record_binding(owner_entry, statement_entry->statement_index_18, destination);
                set_objref_life(statement_entry, owner_entry, indexed_binding);
              }
              else
              {
                own_binding = statement_binding(owner_entry, statement_entry->statement_index_18);
                set_objref_life(statement_entry, owner_entry, own_binding);
              }
            }
          }
        }
      }
    }
    first_block = first_block->next;
  }
}
