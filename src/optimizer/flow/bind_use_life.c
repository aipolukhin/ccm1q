#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"

SdsSourceRewriteUse *find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
int ccm_template_diagnostic(char *Format, int);
extern char str_uninitialized_intermediate[];
int push_diagnostic_position(int);
int report_warning_with_text(char *Format, int);
extern char use_before_definition_warning;
int pop_diagnostic_position(void);
int warning_enabled(int, const char *, ...);
int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
SdsSourceBinding *merge_record_binding(SdsSourceScopeOwner *owner, unsigned int statement_index, const SdsBitmapChunk *incoming_owner_mask);
SdsSourceBinding *set_objref_life(void *context, void *owner_identity, SdsSourceBinding *selected_binding);
SdsSourceBinding *statement_binding(SdsSourceScopeOwner *owner, unsigned int statement_index);
void bind_use_life(SdsSourceStatement *statement, SdsSourceScopeOwner *owner)
{
  const SdsAction *action = statement->action_or_context;
  if ( action->kind == SDS_ACTION_INLINE_ASSEMBLY )
    return;

  SdsSourceRewriteUse *use = find_rewrite_use(statement, owner, 0);
  if ( !use || use->use_count <= use->use_then_definition_count )
    return;

  if ( !use->definition_count )
  {
    SdsSourceVariableAnalysis *variable = owner->source_analysis_or_payload;
    if ( variable && ccm_source_lookup(variable, 0, 1)
      && (variable->flags & 0x8400) == 0 && variable->name[0] )
    {
      if ( variable->flags & 0x400000 )
      {
        if ( compiler_options.fold_branches && compiler_options.extended_branch_folding )
          ccm_template_diagnostic(str_uninitialized_intermediate, (int)variable->name);
      }
      else if ( warning_enabled(compiler_options.additional_warning_level, &use_before_definition_warning) )
      {
        push_diagnostic_position(statement->diagnostic_position);
        report_warning_with_text(&use_before_definition_warning, (int)variable->name);
        variable->flags |= 0x8000u;
        pop_diagnostic_position();
      }
    }
    SdsSourceBinding *binding = statement_binding(owner, statement->statement_index);
    set_objref_life(statement, owner, binding);
    return;
  }

  SdsBitmapChunk *record_bits = bv_new(definition_set_bits, 0);
  for ( const SdsSourceOwnerIndexChunk *chunk = use->record_indices; chunk; chunk = chunk->next )
  {
    const unsigned int *indices = &chunk->first_owner_index;
    for ( int index = 0; index < chunk->count; ++index )
      bv_set(record_bits, indices[index], 1);
  }
  SdsSourceBinding *binding = merge_record_binding(owner, statement->statement_index, record_bits);
  set_objref_life(statement, owner, binding);
}
