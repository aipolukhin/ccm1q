/* 00477e54 switch_direct (READ: emit_switch's 'direct' emitter (the strategy table's entry 1): an indexed jump (t_gdirect) to a table of case and default entries over the narrower signed/unsigned span) */
#include "ccm1q_raw.h"
extern int __cdecl switch_prepare(int, unsigned int *, _DWORD *, _DWORD *) __asm__("FUN_0047adb9");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern char *__cdecl t_gdirect(SdsNodeCandidate *selector, unsigned int table_label, int table_span) __asm__("FUN_004202de");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
extern int __cdecl emit_default_entry(const char *, const char *, unsigned int) __asm__("FUN_0047822d");
extern int __cdecl emit_case_entry(const char *, const char *, int, int) __asm__("FUN_004781c9");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char str_default[] __asm__("s_;_default_004ae2d8");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
void __cdecl switch_direct(int case_table, int switch_action, _DWORD *range) __asm__("FUN_00477e54");

void __cdecl switch_direct(int case_table, int switch_action, _DWORD *range)
{
  const char *label_text; // eax
  int take_entry; // [esp+Ch] [ebp-64h]
  char seen_low; // [esp+10h] [ebp-60h]
  int width_mask; // [esp+14h] [ebp-5Ch]
  char pass; // [esp+18h] [ebp-58h]
  int sign_mask; // [esp+1Ch] [ebp-54h]
  int entry_value; // [esp+20h] [ebp-50h]
  unsigned int table_label; // [esp+24h] [ebp-4Ch]
  char prepared_base[4]; // [esp+28h] [ebp-48h] BYREF
  unsigned int unsigned_cursor; // [esp+2Ch] [ebp-44h]
  int *case_pair; // [esp+30h] [ebp-40h]
  int value_step; // [esp+34h] [ebp-3Ch]
  char label_name[16]; // [esp+38h] [ebp-38h] BYREF
  unsigned int case_index; // [esp+48h] [ebp-28h]
  unsigned int span; // [esp+4Ch] [ebp-24h]
  char prepared_bias[4]; // [esp+50h] [ebp-20h] BYREF
  char *jump_directive; // [esp+54h] [ebp-1Ch]
  int signed_cursor; // [esp+58h] [ebp-18h]
  int signed_span; // [esp+5Ch] [ebp-14h]
  _DWORD *table_view; // [esp+60h] [ebp-10h]
  unsigned int default_label; // [esp+64h] [ebp-Ch]
  int value_shift; // [esp+68h] [ebp-8h]
  _DWORD *case_chunk; // [esp+6Ch] [ebp-4h]

  default_label = *(_DWORD *)(*(_DWORD *)(switch_action + 40) + 12);
  if ( *(_DWORD *)(case_table + 60) )
  {
    table_view = (_DWORD *)case_table;
    if ( *(_DWORD *)(case_table + 68) - *(_DWORD *)(case_table + 64) < (unsigned int)(*(_DWORD *)(case_table + 56) - *(_DWORD *)(case_table + 52)) )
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
    jump_directive = t_gdirect(*(SdsNodeCandidate **)(switch_action + 48), table_label, span);
    select_section(0);
    put_internal_label_line(table_label);
    label_text = gensym(table_label);
    lib_strcpy(label_name, label_text);
    value_step = 1 << value_shift;
    if ( signed_span )
    {
      signed_cursor = *(_DWORD *)(case_table + 64);
      width_mask = low_bit_masks[*(char *)(case_table + 87)];
      sign_mask = sign_bit_masks[*(char *)(case_table + 87)];
      for ( pass = 0; pass < 2; ++pass )
      {
        seen_low = 0;
        for ( case_chunk = *(_DWORD **)(case_table + 44); case_chunk; case_chunk = (_DWORD *)*case_chunk )
        {
          for ( case_index = 0; case_chunk[1] > case_index; ++case_index )
          {
            case_pair = &case_chunk[2 * case_index + 2];
            entry_value = width_mask & *case_pair;
            if ( (entry_value & sign_mask) != 0 )
              entry_value |= ~width_mask;
            if ( *(_DWORD *)(case_table + 64) == entry_value )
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
      unsigned_cursor = *(_DWORD *)(case_table + 52);
      for ( case_chunk = *(_DWORD **)(case_table + 44); case_chunk; case_chunk = (_DWORD *)*case_chunk )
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
  else if ( !falls_into((_DWORD *)switch_action, *(_DWORD *)(switch_action + 40)) )
  {
    emit_jump_to_label(branch_always_code, default_label, str_default);
  }
}
