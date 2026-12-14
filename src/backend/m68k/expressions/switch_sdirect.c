#include "compiler_abi.h"
#include "driver_streams.h"
#include "switch_strategy.h"

int fits_unsigned(int, int);
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
int ccm_new_internal_name_id(void);
int select_section(int);
int put_internal_label_line(unsigned int);
unsigned char *gensym(unsigned int);
char *lib_strcpy(char *Destination, const char *Source);
int emit_value_table_entry(const char *, int, int);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
int lib_flsbuf(int Ch, FILE *File);
extern char switch_alignment_flush_digits[];
extern int function_alignment;
extern char switch_alignment_digits[];
int falls_into(unsigned int *, int);
int emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
int switch_sdirect(SdsSourceBranchTable *cases, SdsSourceFlowBlock *block, const SdsSwitchOffset *range)
{
  int result;
  const char *label_text;
  unsigned int scaled_entry;
  unsigned int shifted_entry;
  int take_entry;
  unsigned int scaled_value;
  unsigned int shifted_value;
  unsigned int scaled_low;
  unsigned int shifted_low;
  unsigned int case_value;
  unsigned int entry_value;
  unsigned int offsets_label;
  unsigned int prepared_base;
  int width_mask;
  unsigned int low_index;
  const unsigned int missing_index = (unsigned int)-1;
  unsigned int low_value;
  unsigned int case_count;
  unsigned int values_label;
  const SdsSwitchCase *entry;
  int sign_mask;
  char offsets_name[16];
  int value_span;
  unsigned int pair_index;
  unsigned int case_index;
  const char *offset_directive;
  int entry_width;
  int prepared_bias;
  char pass;
  int default_label;
  int value_shift;
  const char *value_directive;
  const SdsSwitchCaseChunk *case_chunk;

  default_label = block->branch_target->emission_label;
  if ( cases->sorted_case_count )
  {
    case_count = cases->sorted_case_count;
    if ( range->base )
    {
      if ( cases->sorted_maximum - cases->sorted_minimum <= ((unsigned int)cases->sorted_signed_maximum - (unsigned int)cases->sorted_signed_minimum) )
        low_value = cases->sorted_minimum;
      else
        low_value = cases->sorted_signed_minimum;
    }
    else
    {
      low_value = cases->sorted_minimum;
    }
    value_shift = switch_prepare(block, &prepared_base, &prepared_bias, range);
    value_span = range->span;
    if ( fits_unsigned(value_span, 8) )
    {
      entry_width = 1;
    }
    else if ( fits_unsigned(value_span, 16) )
    {
      entry_width = 2;
    }
    else
    {
      entry_width = 4;
    }
    width_mask = low_bit_masks[8 * entry_width];
    sign_mask = sign_bit_masks[8 * entry_width];
    low_value &= width_mask;
    if ( (low_value & sign_mask) != 0 )
      low_value |= ~width_mask;
    if ( prepared_bias == -1 )
    {
      if ( value_shift )
        shifted_low = (low_value - prepared_base) >> value_shift;
      else
        shifted_low = low_value - prepared_base;
      low_value = shifted_low & width_mask;
    }
    else if ( prepared_bias < 2 )
    {
      if ( value_shift )
        scaled_low = low_value >> value_shift;
      else
        scaled_low = low_value;
      low_value = width_mask & (scaled_low - prepared_base);
    }
    offsets_label = ccm_new_internal_name_id();
    values_label = ccm_new_internal_name_id();
    offset_directive = t_gsdirect(block->branch_expression, offsets_label, values_label, case_count, entry_width, &value_directive, default_label);
    select_section(0);
    put_internal_label_line(offsets_label);
    label_text = (const char *)gensym(offsets_label);
    lib_strcpy(offsets_name, label_text);
    case_chunk = cases->sorted_targets;
    low_index = missing_index;
    case_index = 0;
    while ( case_chunk && low_index == missing_index )
    {
      for ( pair_index = 0; low_index == missing_index && case_chunk->count > pair_index; ++pair_index )
      {
        entry = &case_chunk->entries[pair_index];
        entry_value = width_mask & entry->value;
        if ( (sign_mask & entry_value) != 0 )
          entry_value |= ~width_mask;
        if ( prepared_bias == -1 )
        {
          if ( value_shift )
            shifted_value = (entry_value - prepared_base) >> value_shift;
          else
            shifted_value = entry_value - prepared_base;
          entry_value = shifted_value & width_mask;
        }
        else if ( prepared_bias < 2 )
        {
          if ( value_shift )
            scaled_value = entry_value >> value_shift;
          else
            scaled_value = entry_value;
          entry_value = width_mask & (scaled_value - prepared_base);
        }
        if ( low_value == entry_value )
          low_index = case_index;
        ++case_index;
      }
      case_chunk = case_chunk->next;
    }
    for ( case_index = low_index; case_index; --case_index )
      gen_tabentry(cases, case_index - 1, offset_directive, offsets_name);
    for ( case_index = case_count; low_index < case_index; --case_index )
      gen_tabentry(cases, case_index - 1, offset_directive, offsets_name);
    select_section(0);
    put_internal_label_line(values_label);
    for ( pass = 0; ; ++pass )
    {
      result = pass;
      if ( pass >= 2 )
        break;
      case_index = 0;
      for ( case_chunk = cases->sorted_targets; case_chunk; case_chunk = case_chunk->next )
      {
        for ( pair_index = 0; case_chunk->count > pair_index; ++pair_index )
        {
          if ( pass )
            take_entry = low_index > case_index;
          else
            take_entry = low_index <= case_index;
          if ( take_entry )
          {
            entry = &case_chunk->entries[pair_index];
            case_value = entry->value;
            if ( prepared_bias == -1 )
            {
              if ( value_shift )
                shifted_entry = (case_value - prepared_base) >> value_shift;
              else
                shifted_entry = case_value - prepared_base;
              emit_value_table_entry(value_directive, shifted_entry & width_mask, entry->value);
            }
            else if ( prepared_bias < 2 )
            {
              if ( value_shift )
                scaled_entry = case_value >> value_shift;
              else
                scaled_entry = entry->value;
              emit_value_table_entry(value_directive, width_mask & (scaled_entry - prepared_base), entry->value);
            }
            else
            {
              emit_value_table_entry(value_directive, case_value, entry->value);
            }
          }
          ++case_index;
        }
      }
    }
    if ( function_alignment != 1 )
    {
      lib_fputs(align_directive_text, asm_output);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(switch_alignment_flush_digits[function_alignment], asm_output);
      else
        *asm_output->_ptr++ = switch_alignment_digits[function_alignment];
      if ( --asm_output->_cnt < 0 )
      {
        return lib_flsbuf(10, asm_output);
      }
      else
      {
        *asm_output->_ptr = 10;
        result = (int)asm_output;
        ++asm_output->_ptr;
      }
    }
  }
  else
  {
    result = falls_into((unsigned int *)block, (int)block->branch_target);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
