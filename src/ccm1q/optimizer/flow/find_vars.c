#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern SdsSourceScopeOwner *scope_owner_list;
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern SdsSourceRewriteUse *__cdecl bind_use_life(unsigned int *context_handle, SdsSourceScopeOwner *owner_identity);
extern int __cdecl bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern SdsSourceBinding *__cdecl merge_record_binding(SdsSourceScopeOwner *owner, unsigned int statement_index, const SdsBitmapChunk *incoming_owner_mask);
extern SdsSourceBinding *__cdecl set_objref_life(void *context, void *owner_identity, SdsSourceBinding *selected_binding);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl ccm_template_error(char *Source);
extern char str_find_vars_addflag[];
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern SdsSourceBinding *__cdecl statement_binding(SdsSourceScopeOwner *owner, unsigned int statement_index);
void __cdecl find_vars(SdsSourceFlowBlock *first_block);

void __cdecl find_vars(SdsSourceFlowBlock *first_block)
{
  SdsSourceBinding *own_binding;
  int index_at;
  int index_count;
  SdsSourceBinding *indexed_binding;
  struct SdsSourceOwnerIndexChunk *index_chunk;
  SdsSourceBinding *masked_binding;
  SdsSourceRewriteUse *owner_use;
  char live_records;
  SdsSourceBinding *source_binding;
  SdsSourceBinding *destination_binding;
  int live_out;
  int live_in;
  SdsSourceScopeOwner *owner_entry;
  SdsSourceStatement *statement_entry;
  SdsBitmapChunk *destination;
  SdsBitmapChunk *source;

  destination = bv_new(definition_set_bits, 0);
  source = bv_new(definition_set_bits, 0);
  while ( first_block )
  {
    for ( statement_entry = first_block->first_statement; statement_entry; statement_entry = statement_entry->next )
    {
      for ( owner_entry = scope_owner_list; owner_entry; owner_entry = owner_entry->next_in_source_owner_list )
      {
        if ( owner_entry->membership_index != -1 )
        {
          live_in = bv_test(&statement_entry->live_in->next, owner_entry->membership_index);
          live_out = bv_test(&statement_entry->live_out->next, owner_entry->membership_index);
          if ( live_in || live_out )
          {
            live_records = 0;
            if ( live_in )
            {
              bv_cpy(destination, statement_entry->reaching_definitions_in);
              if ( owner_entry->related_record_mask
                && bv_and_any(destination, owner_entry->related_record_mask) )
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
              bv_cpy(source, statement_entry->reaching_definitions_out);
              if ( owner_entry->related_record_mask && bv_and_any(source, owner_entry->related_record_mask) )
                live_records += 2;
              else
                bind_use_life(statement_entry, owner_entry);
            }
            switch ( live_records )
            {
              case 0:
                continue;
              case 1:
                goto record_destination_binding;
              case 2:
                source_binding = merge_record_binding(owner_entry, statement_entry->statement_index, source);
                set_objref_life(statement_entry, owner_entry, source_binding);
                break;
              case 3:
                bv_or(destination, source);
record_destination_binding:
                destination_binding = merge_record_binding(owner_entry, statement_entry->statement_index, destination);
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
              bv_cpy(destination, statement_entry->reaching_definitions_out);
              if ( owner_entry->related_record_mask
                && bv_and_any(destination, owner_entry->related_record_mask) )
              {
                masked_binding = merge_record_binding(owner_entry, statement_entry->statement_index, destination);
                set_objref_life(statement_entry, owner_entry, masked_binding);
              }
              else if ( owner_use->definition_count && owner_use->use_count && owner_use->use_then_definition_count )
              {
                for ( index_chunk = owner_use->record_indices; index_chunk; index_chunk = index_chunk->next )
                {
                  index_count = index_chunk->count;
                  for ( index_at = 0; index_at < index_count; ++index_at )
                    bv_set(destination, *(&index_chunk->first_owner_index + index_at), 1);
                }
                indexed_binding = merge_record_binding(owner_entry, statement_entry->statement_index, destination);
                set_objref_life(statement_entry, owner_entry, indexed_binding);
              }
              else
              {
                own_binding = statement_binding(owner_entry, statement_entry->statement_index);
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
