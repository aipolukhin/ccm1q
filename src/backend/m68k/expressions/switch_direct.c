#include "compiler_abi.h"
extern int __cdecl switch_prepare(int, unsigned int *, unsigned int *, unsigned int *);
extern int ccm_new_internal_name_id();
extern char *__cdecl t_gdirect(SdsExpression *selector, unsigned int table_label, int table_span);
extern int __cdecl select_section(int);
extern int __cdecl put_internal_label_line(unsigned int);
extern unsigned char *__cdecl gensym(unsigned int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
extern int __cdecl emit_default_entry(const char *, const char *, unsigned int);
extern int __cdecl emit_case_entry(const char *, const char *, int, int);
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern char str_default[];
extern int __cdecl falls_into(unsigned int *, int);
void __cdecl switch_direct(int case_table, int switch_action, unsigned int *range);

void __cdecl switch_direct(int case_table, int switch_action, unsigned int *range)
{
  const char *label_text;
  int take_entry;
  char seen_low;
  int width_mask;
  char pass;
  int sign_mask;
  int entry_value;
  unsigned int table_label;
  char prepared_base[4];
  unsigned int unsigned_cursor;
  int *case_pair;
  int value_step;
  char label_name[16];
  unsigned int case_index;
  unsigned int span;
  char prepared_bias[4];
  char *jump_directive;
  int signed_cursor;
  int signed_span;
  unsigned int *table_view;
  unsigned int default_label;
  int value_shift;
  unsigned int *case_chunk;

  default_label = *(unsigned int *)(*(unsigned int *)(switch_action + 40) + 12);
  if ( *(unsigned int *)(case_table + 60) )
  {
    table_view = (unsigned int *)case_table;
    if ( *(unsigned int *)(case_table + 68) - *(unsigned int *)(case_table + 64) < (unsigned int)(*(unsigned int *)(case_table + 56) - *(unsigned int *)(case_table + 52)) )
    {
      span = table_view[17] - table_view[16];
      signed_span = 1;
    }
    else
    {
      span = table_view[14] - table_view[13];
      signed_span = 0;
    }
    value_shift = switch_prepare(switch_action, (unsigned int *)prepared_base, prepared_bias, range);
    if ( value_shift )
      span >>= value_shift;
    table_label = ccm_new_internal_name_id();
    jump_directive = t_gdirect(*(SdsExpression **)(switch_action + 48), table_label, span);
    select_section(0);
    put_internal_label_line(table_label);
    label_text = gensym(table_label);
    lib_strcpy(label_name, label_text);
    value_step = 1 << value_shift;
    if ( signed_span )
    {
      signed_cursor = *(unsigned int *)(case_table + 64);
      width_mask = low_bit_masks[*(char *)(case_table + 87)];
      sign_mask = sign_bit_masks[*(char *)(case_table + 87)];
      for ( pass = 0; pass < 2; ++pass )
      {
        seen_low = 0;
        for ( case_chunk = *(unsigned int **)(case_table + 44); case_chunk; case_chunk = (unsigned int *)*case_chunk )
        {
          for ( case_index = 0; case_chunk[1] > case_index; ++case_index )
          {
            case_pair = &case_chunk[2 * case_index + 2];
            entry_value = width_mask & *case_pair;
            if ( (entry_value & sign_mask) != 0 )
              entry_value |= ~width_mask;
            if ( *(unsigned int *)(case_table + 64) == entry_value )
              seen_low = 1;
            if ( pass )
              take_entry = seen_low == 0;
            else
              take_entry = seen_low;
            if ( take_entry )
            {
              while ( entry_value > signed_cursor )
              {
                emit_default_entry(jump_directive, label_name, default_label);
                signed_cursor += value_step;
              }
              emit_case_entry(jump_directive, label_name, case_pair[1], *case_pair);
              signed_cursor += value_step;
            }
          }
        }
      }
    }
    else
    {
      unsigned_cursor = *(unsigned int *)(case_table + 52);
      for ( case_chunk = *(unsigned int **)(case_table + 44); case_chunk; case_chunk = (unsigned int *)*case_chunk )
      {
        case_index = 0;
        while ( case_chunk[1] > case_index )
        {
          case_pair = &case_chunk[2 * case_index + 2];
          while ( *case_pair > unsigned_cursor )
          {
            emit_default_entry(jump_directive, label_name, default_label);
            unsigned_cursor += value_step;
          }
          emit_case_entry(jump_directive, label_name, case_pair[1], *case_pair);
          ++case_index;
          unsigned_cursor += value_step;
        }
      }
    }
  }
  else if ( !falls_into((unsigned int *)switch_action, *(unsigned int *)(switch_action + 40)) )
  {
    emit_jump_to_label(branch_always_code, default_label, str_default);
  }
}
