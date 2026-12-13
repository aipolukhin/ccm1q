#include "compiler_abi.h"
#include "options_file.h"
extern SdsSourceRewriteUse *__cdecl find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern int __cdecl ccm_template_diagnostic(char *Format, int);
extern char str_uninitialized_intermediate[];
extern int __cdecl push_diagnostic_position(int);
extern int __cdecl report_warning_with_text(char *Format, int);
extern char use_before_definition_warning;
extern int pop_diagnostic_position();
extern int warning_enabled(int, const char *, ...);
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern SdsSourceBinding *__cdecl merge_record_binding(SdsSourceScopeOwner *owner, unsigned int statement_index, const SdsBitmapChunk *incoming_owner_mask);
extern SdsSourceBinding *__cdecl set_objref_life(void *context, void *owner_identity, SdsSourceBinding *selected_binding);
extern SdsSourceBinding *__cdecl statement_binding(SdsSourceScopeOwner *owner, unsigned int statement_index);
SdsSourceRewriteUse *__cdecl bind_use_life(unsigned int *context_handle, SdsSourceScopeOwner *owner_identity);

SdsSourceRewriteUse *__cdecl bind_use_life(unsigned int *context_handle, SdsSourceScopeOwner *owner_identity)
{
  SdsSourceRewriteUse *result;
  int index_at;
  int index_count;
  SdsBitmapChunk *record_bits;
  struct SdsSourceOwnerIndexChunk *index_chunk;
  SdsSourceVariableAnalysis *variable;
  SdsSourceBinding *record_binding;
  SdsSourceBinding *statement_life;
  SdsSourceRewriteUse *owner_use;

  result = (SdsSourceRewriteUse *)context_handle[4];
  if ( CCM1Q_BYTE_1(result->variant_binding) != 4 )
  {
    result = find_rewrite_use(context_handle, owner_identity, 0);
    owner_use = result;
    if ( result )
    {
      if ( result->use_count - result->use_then_definition_count > 0 )
      {
        if ( !result->definition_count )
        {
          variable = (SdsSourceVariableAnalysis *)owner_identity->source_analysis_or_payload;
          if ( variable )
          {
            if ( ccm_source_lookup(variable, 0, 1)
              && (variable->flags & 0x8400) == 0
              && variable->name[0] )
            {
              if ( (variable->flags & 0x400000) != 0 )
              {
                if ( compiler_options.fold_branches && compiler_options.extended_branch_folding )
                  ccm_template_diagnostic(str_uninitialized_intermediate, (int)variable->name);
              }
              else if ( warning_enabled(compiler_options.additional_warning_level, &use_before_definition_warning) )
              {
                push_diagnostic_position(*context_handle);
                report_warning_with_text(&use_before_definition_warning, (int)variable->name);
                variable->flags |= 0x8000u;
                pop_diagnostic_position();
              }
            }
          }
        }
        if ( owner_use->definition_count )
        {
          record_bits = bv_new(definition_set_bits, 0);
          for ( index_chunk = owner_use->record_indices; index_chunk; index_chunk = index_chunk->next )
          {
            index_count = index_chunk->count;
            for ( index_at = 0; index_count > index_at; ++index_at )
              bv_set(record_bits, *(&index_chunk->first_owner_index + index_at), 1);
          }
          record_binding = merge_record_binding(owner_identity, context_handle[6], record_bits);
          return (SdsSourceRewriteUse *)set_objref_life(context_handle, owner_identity, record_binding);
        }
        else
        {
          statement_life = statement_binding(owner_identity, context_handle[6]);
          return (SdsSourceRewriteUse *)set_objref_life(context_handle, owner_identity, statement_life);
        }
      }
    }
  }
  return result;
}
