#include "compiler_abi.h"
#include "options_file.h"
#include "liveness_actions.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_lv_repair_action_action[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char lv_repair_action_trace_end[];
void bv_clear(SdsBitmapChunk *destination);
int ccm_template_error(char *Source);
extern char str_lv_repair_action[];
SdsBitmapChunk *alias_class_owners(unsigned int class_index);
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern unsigned int alias_definition_index_limit;
void bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void lv_repair_action(SdsSourceStatement *statement)
{
  if ( !compiler_options.track_scope_lifetimes )
    return;
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_lv_repair_action_action);
    print_hex_word(&debug_output_file, (int)statement->action_or_context);
    lib_printf(lv_repair_action_trace_end);
  }
  if ( statement->live_kill )
  {
    bv_clear(statement->live_kill);
    bv_clear(statement->live_gen);
  }
  else
  {
    ccm_template_error(str_lv_repair_action);
  }

  const SdsSourceFlowBlock *block = statement->owner_block;
  if ( block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION && block->statement_tail == statement )
    return;

  for ( const SdsSourceUseRecord *use = statement->first_use; use; use = use->next )
  {
    if ( use->alias_class )
    {
      bv_or(statement->live_gen, alias_class_owners(use->alias_class));
      continue;
    }

    const SdsSourceScopeOwner *owner = use->owner_identity;
    unsigned int bit = owner->membership_index;
    if ( bit == (unsigned int)-1 )
      continue;
    if ( use->use_count != use->use_then_definition_count )
      bv_set(statement->live_gen, bit, 1);
    if ( use->definition_count )
    {
      for ( const SdsSourceOwnerIndexChunk *chunk = use->record_indices; chunk; chunk = chunk->next )
      {
        const unsigned int *indices = &chunk->first_owner_index;
        for ( int index = 0; index < chunk->count; ++index )
        {
          if ( indices[index] >= alias_definition_index_limit )
            bv_set(statement->live_kill, bit, 1);
        }
      }
      bv_set(statement->live_kill, bit, 1);
    }
  }
  bv_sub(statement->live_kill, statement->live_gen);
}
