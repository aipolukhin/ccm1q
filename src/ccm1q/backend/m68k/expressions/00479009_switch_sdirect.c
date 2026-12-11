/* 00479009 switch_sdirect (READ: emit_switch's 'sdirect' emitter (the strategy table 004ae1e8's entry 4, cost offset_table_cost): with cases, the entry width (1, 2, 4 by the values' span), the prepared values (switch_prepare's base and shift), two labels; t_gsdirect's search (MOVE.L #values-1,A0 / ADDQ / CMP.x (PC,A0.L) / DBLS / BNE default) and indexed jump; the offset table (gen_tabentry) from the case below the low value down, then from the last case down to it; the value table (emit_value_table_entry) from it on, then the earlier ones; the alignment line; without cases the default jump unless the switch falls into it. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl switch_prepare(int, unsigned int *, _DWORD *, _DWORD *) __asm__("FUN_0047adb9");
extern BOOL __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _DWORD __cdecl t_gsdirect(_DWORD, unsigned int, unsigned int, unsigned int, int, int *, int) __asm__("FUN_0042068b");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern _DWORD __cdecl gen_tabentry(_DWORD *, unsigned int, int, char *) __asm__("FUN_004796bb");
extern _DWORD __cdecl emit_value_table_entry(int, unsigned int, unsigned int) __asm__("FUN_004797a0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *align_directive_text __asm__("PTR_s_ALIGN_004ae7ac");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char str_012345678_004ae424[] __asm__("s_012345678_004ae424");
extern int function_alignment __asm__("DAT_004bc7d0");
extern char str_012345678_004ae418[] __asm__("s_012345678_004ae418");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char str_default[] __asm__("s_;_default_004ae2d8");
int __cdecl switch_sdirect(_DWORD *case_table, _DWORD *switch_action, _DWORD *range) __asm__("FUN_00479009");

int __cdecl switch_sdirect(_DWORD *case_table, _DWORD *switch_action, _DWORD *range)
{
  int result; // eax
  const char *label_text; // eax
  unsigned int scaled_entry; // [esp+18h] [ebp-88h]
  unsigned int shifted_entry; // [esp+1Ch] [ebp-84h]
  BOOL take_entry; // [esp+20h] [ebp-80h]
  unsigned int scaled_value; // [esp+24h] [ebp-7Ch]
  unsigned int shifted_value; // [esp+28h] [ebp-78h]
  unsigned int scaled_low; // [esp+2Ch] [ebp-74h]
  unsigned int shifted_low; // [esp+30h] [ebp-70h]
  unsigned int case_value; // [esp+34h] [ebp-6Ch]
  unsigned int entry_value; // [esp+38h] [ebp-68h]
  unsigned int offsets_label; // [esp+3Ch] [ebp-64h]
  unsigned int prepared_base; // [esp+40h] [ebp-60h] BYREF
  int width_mask; // [esp+44h] [ebp-5Ch]
  unsigned int low_index; // [esp+48h] [ebp-58h]
  unsigned int low_value; // [esp+4Ch] [ebp-54h]
  unsigned int case_count; // [esp+50h] [ebp-50h]
  unsigned int values_label; // [esp+54h] [ebp-4Ch]
  unsigned int *case_pair; // [esp+58h] [ebp-48h]
  int sign_mask; // [esp+5Ch] [ebp-44h]
  char offsets_name[16]; // [esp+60h] [ebp-40h] BYREF
  int value_span; // [esp+70h] [ebp-30h]
  unsigned int pair_index; // [esp+74h] [ebp-2Ch]
  unsigned int case_index; // [esp+78h] [ebp-28h]
  int offset_directive; // [esp+7Ch] [ebp-24h]
  int entry_width; // [esp+80h] [ebp-20h]
  unsigned int prepared_bias; // [esp+84h] [ebp-1Ch] BYREF
  char pass; // [esp+88h] [ebp-18h]
  _DWORD *table_view; // [esp+8Ch] [ebp-14h]
  int default_label; // [esp+90h] [ebp-10h]
  int value_shift; // [esp+94h] [ebp-Ch]
  int value_directive; // [esp+98h] [ebp-8h] BYREF
  _DWORD *case_chunk; // [esp+9Ch] [ebp-4h]

  default_label = *(_DWORD *)(switch_action[10] + 12);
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
    case_chunk = (_DWORD *)case_table[11];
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
      case_chunk = (_DWORD *)*case_chunk;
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
      for ( case_chunk = (_DWORD *)case_table[11]; case_chunk; case_chunk = (_DWORD *)*case_chunk )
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
        lib_flsbuf(str_012345678_004ae424[function_alignment], asm_output);
      else
        *asm_output->_ptr++ = str_012345678_004ae418[function_alignment];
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
