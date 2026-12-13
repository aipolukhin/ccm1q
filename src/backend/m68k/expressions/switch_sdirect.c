#include "compiler_abi.h"
extern int __cdecl switch_prepare(int, unsigned int *, unsigned int *, unsigned int *);
extern int __cdecl fits_unsigned(int, int);
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
extern int ccm_new_internal_name_id();
extern unsigned int __cdecl t_gsdirect(unsigned int, unsigned int, unsigned int, unsigned int, int, int *, int);
extern int __cdecl select_section(int);
extern int __cdecl put_internal_label_line(unsigned int);
extern unsigned char *__cdecl gensym(unsigned int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern unsigned int __cdecl gen_tabentry(unsigned int *, unsigned int, int, char *);
extern unsigned int __cdecl emit_value_table_entry(int, unsigned int, unsigned int);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern FILE *asm_output;
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char switch_alignment_flush_digits[];
extern int function_alignment;
extern char switch_alignment_digits[];
extern int __cdecl falls_into(unsigned int *, int);
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
int __cdecl switch_sdirect(unsigned int *case_table, unsigned int *switch_action, unsigned int *range);

int __cdecl switch_sdirect(unsigned int *case_table, unsigned int *switch_action, unsigned int *range)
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
  unsigned int low_value;
  unsigned int case_count;
  unsigned int values_label;
  unsigned int *case_pair;
  int sign_mask;
  char offsets_name[16];
  int value_span;
  unsigned int pair_index;
  unsigned int case_index;
  int offset_directive;
  int entry_width;
  unsigned int prepared_bias;
  char pass;
  unsigned int *table_view;
  int default_label;
  int value_shift;
  int value_directive;
  unsigned int *case_chunk;

  default_label = *(unsigned int *)(switch_action[10] + 12);
  if ( case_table[15] )
  {
    table_view = case_table;
    case_count = case_table[15];
    if ( range[2] )
    {
      if ( table_view[14] - table_view[13] <= (unsigned int)(table_view[17] - table_view[16]) )
        low_value = table_view[13];
      else
        low_value = table_view[16];
    }
    else
    {
      low_value = table_view[13];
    }
    value_shift = switch_prepare((int)switch_action, &prepared_base, &prepared_bias, range);
    value_span = range[3];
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
    offset_directive = t_gsdirect(switch_action[12], offsets_label, values_label, case_count, entry_width, &value_directive, default_label);
    select_section(0);
    put_internal_label_line(offsets_label);
    label_text = gensym(offsets_label);
    lib_strcpy(offsets_name, label_text);
    case_chunk = (unsigned int *)case_table[11];
    low_index = -1;
    case_index = 0;
    while ( case_chunk && low_index == -1 )
    {
      for ( pair_index = 0; low_index == -1 && case_chunk[1] > pair_index; ++pair_index )
      {
        case_pair = &case_chunk[2 * pair_index + 2];
        entry_value = width_mask & *case_pair;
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
      case_chunk = (unsigned int *)*case_chunk;
    }
    for ( case_index = low_index; case_index; --case_index )
      gen_tabentry(case_table, case_index - 1, offset_directive, offsets_name);
    for ( case_index = case_count; low_index < case_index; --case_index )
      gen_tabentry(case_table, case_index - 1, offset_directive, offsets_name);
    select_section(0);
    put_internal_label_line(values_label);
    for ( pass = 0; ; ++pass )
    {
      result = pass;
      if ( pass >= 2 )
        break;
      case_index = 0;
      for ( case_chunk = (unsigned int *)case_table[11]; case_chunk; case_chunk = (unsigned int *)*case_chunk )
      {
        for ( pair_index = 0; case_chunk[1] > pair_index; ++pair_index )
        {
          if ( pass )
            take_entry = low_index > case_index;
          else
            take_entry = low_index <= case_index;
          if ( take_entry )
          {
            case_pair = &case_chunk[2 * pair_index + 2];
            case_value = *case_pair;
            if ( prepared_bias == -1 )
            {
              if ( value_shift )
                shifted_entry = (case_value - prepared_base) >> value_shift;
              else
                shifted_entry = case_value - prepared_base;
              emit_value_table_entry(value_directive, shifted_entry & width_mask, *case_pair);
            }
            else if ( prepared_bias < 2 )
            {
              if ( value_shift )
                scaled_entry = case_value >> value_shift;
              else
                scaled_entry = *case_pair;
              emit_value_table_entry(value_directive, width_mask & (scaled_entry - prepared_base), *case_pair);
            }
            else
            {
              emit_value_table_entry(value_directive, case_value, *case_pair);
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
    result = falls_into(switch_action, switch_action[10]);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
