#include "compiler_abi.h"
#include "switch_strategy.h"

int switch_prepare(int, unsigned int *, unsigned int *, unsigned int *);
int ccm_new_internal_name_id(void);
char *t_gdirect(SdsExpression *selector, unsigned int table_label, int table_span);
int select_section(int);
int put_internal_label_line(unsigned int);
unsigned char *gensym(unsigned int);
char *lib_strcpy(char *Destination, const char *Source);
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
int emit_default_entry(const char *, const char *, unsigned int);
int emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
int falls_into(unsigned int *, int);
void switch_direct(SdsSourceBranchTable *cases, SdsSourceFlowBlock *block, unsigned int *range)
{
  unsigned int default_label = block->branch_target->emission_label;
  if ( !cases->sorted_case_count )
  {
    if ( !falls_into((unsigned int *)block, (int)block->branch_target) )
      emit_jump_to_label(branch_always_code, default_label, str_default);
    return;
  }

  unsigned int signed_span = (unsigned int)cases->sorted_signed_maximum - (unsigned int)cases->sorted_signed_minimum;
  unsigned int unsigned_span = cases->sorted_maximum - cases->sorted_minimum;
  int needs_signed_order = signed_span < unsigned_span;
  unsigned int span = needs_signed_order ? signed_span : unsigned_span;
  unsigned int base;
  unsigned int bias;
  int value_shift = switch_prepare((int)block, &base, &bias, range);
  if ( value_shift )
    span >>= value_shift;

  unsigned int table_label = ccm_new_internal_name_id();
  char *jump_directive = t_gdirect(block->branch_expression, table_label, span);
  select_section(0);
  put_internal_label_line(table_label);
  char label_name[16];
  lib_strcpy(label_name, (const char *)gensym(table_label));

  int value_step = 1 << value_shift;
  if ( needs_signed_order )
  {
    int cursor = cases->sorted_signed_minimum;
    int width_mask = low_bit_masks[(int)cases->case_width];
    int sign_mask = sign_bit_masks[(int)cases->case_width];
    for ( int pass = 0; pass < 2; ++pass )
    {
      int seen_minimum = 0;
      for ( const SdsSwitchCaseChunk *chunk = cases->sorted_targets; chunk; chunk = chunk->next )
      {
        for ( unsigned int index = 0; index < chunk->count; ++index )
        {
          const SdsSwitchCase *entry = &chunk->entries[index];
          int value = width_mask & entry->value;
          if ( value & sign_mask )
            value |= ~width_mask;
          if ( value == cases->sorted_signed_minimum )
            seen_minimum = 1;
          if ( pass ? seen_minimum : !seen_minimum )
            continue;
          while ( value > cursor )
          {
            emit_default_entry(jump_directive, label_name, default_label);
            cursor += value_step;
          }
          emit_case_entry(jump_directive, label_name, entry->target_block, entry->value);
          cursor += value_step;
        }
      }
    }
  }
  else
  {
    unsigned int cursor = cases->sorted_minimum;
    for ( const SdsSwitchCaseChunk *chunk = cases->sorted_targets; chunk; chunk = chunk->next )
    {
      for ( unsigned int index = 0; index < chunk->count; ++index )
      {
        const SdsSwitchCase *entry = &chunk->entries[index];
        while ( (unsigned int)entry->value > cursor )
        {
          emit_default_entry(jump_directive, label_name, default_label);
          cursor += value_step;
        }
        emit_case_entry(jump_directive, label_name, entry->target_block, entry->value);
        cursor += value_step;
      }
    }
  }
}
