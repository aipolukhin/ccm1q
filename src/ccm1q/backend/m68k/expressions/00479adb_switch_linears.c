/* 00479adb switch_linears (READ: emit_switch's 'linears' emitter (the strategy table 004ae1e8's entry 2, cost run_table_cost): with cases, the selector ranged (switch_range: the shift) and typed (copy_words8); over the sorted cases a run of consecutive values (step 1 << shift) to one label: one or two cases compared each (make_node 86, or 87 for the last case going where the switch falls) with its case comment; a longer run a range: a compare below its first value to the default (88) unless it follows the previous case, then a compare to its last value (90, or 89 for the last run going where the switch falls) with the cases comment; a case to the default label its comment on its own line; at the end the default jump unless the last went there or (opt_27) the switch falls into it; without cases the default jump unless it falls into it. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy). Its three 16-byte iterators typed in the owned IDB (the original compiler trace BINARY: next_chunk_iterator copies 16 bytes, chunk_entry_first/second read +4/+8), as the build's iterators16 repair of run_table_cost.) */
#include "ccm1q_raw.h"
typedef struct ccm_iterator16 ccm_iterator16;
/* 126 */
#pragma pack(push, 4)
struct ccm_iterator16
{
  unsigned int index00;
  unsigned int chunk04;
  unsigned int relative08;
  unsigned int owner0c;
};
#pragma pack(pop)
extern int __cdecl switch_range(int, _DWORD *) __asm__("FUN_0047a669");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int) __asm__("FUN_0047a241");
extern _DWORD *__cdecl next_chunk_iterator(_DWORD *, _DWORD *) __asm__("FUN_0047a0e0");
extern int __cdecl chunk_entry_first(int) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second(int) __asm__("FUN_0047a221");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern int __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern char str_default[] __asm__("s_;_default_004ae2d8");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char case_comment_indent[] __asm__("DAT_004ae468");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char case_comment_end[] __asm__("DAT_004ae46c");
extern char str_cases_0x_to_0x[] __asm__("s_;_cases_%lu(0x%lX)_to_%lu(0x%lX)_004ae300");
extern char cases_comment_indent[] __asm__("DAT_004ae460");
extern char cases_comment_end[] __asm__("DAT_004ae464");
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern char opt_27 __asm__("DAT_004be667");
int __cdecl switch_linears(unsigned int case_table, _DWORD *switch_action, _DWORD *range) __asm__("FUN_00479adb");

int __cdecl switch_linears(unsigned int case_table, _DWORD *switch_action, _DWORD *range)
{
  int result; // eax
  int next_first; // ebx
  int cursor_first; // eax
  unsigned int run_first; // eax
  SdsNodeCandidate *low_constant; // eax
  unsigned int run_last; // eax
  int last_target_record; // eax
  int run_low_text; // eax
  SdsNodeCandidate *run_constant; // eax
  unsigned int single_value; // eax
  int single_target_record; // eax
  SdsNodeCandidate *single_constant; // eax
  int run_low_hex; // [esp-Ch] [ebp-F4h]
  unsigned int run_high_text; // [esp-8h] [ebp-F0h]
  unsigned int run_high_hex; // [esp-4h] [ebp-ECh]
  int advance_buffer[6]; // [esp+Ch] [ebp-DCh] BYREF
  int next_buffer[4]; // [esp+24h] [ebp-C4h] BYREF
  unsigned int start_buffer[4]; // [esp+34h] [ebp-B4h] BYREF
  int next_record; // [esp+44h] [ebp-A4h]
  int cursor_record; // [esp+48h] [ebp-A0h]
  int target_label; // [esp+4Ch] [ebp-9Ch]
  char comment_text[68]; // [esp+50h] [ebp-98h] BYREF
  unsigned int shifted_value; // [esp+94h] [ebp-54h]
  ccm_iterator16 cursor; // [esp+98h] [ebp-50h] BYREF
  int default_label; // [esp+A8h] [ebp-40h]
  _DWORD *selector; // [esp+ACh] [ebp-3Ch]
  _DWORD selector_type[2]; // [esp+B0h] [ebp-38h] BYREF
  ccm_iterator16 next_cursor; // [esp+B8h] [ebp-30h] BYREF
  ccm_iterator16 run_start; // [esp+C8h] [ebp-20h] BYREF
  int next_expected; // [esp+D8h] [ebp-10h]
  unsigned __int8 compare_opcode; // [esp+DCh] [ebp-Ch]
  int compare_node; // [esp+E0h] [ebp-8h]
  int value_shift; // [esp+E4h] [ebp-4h]

  default_label = *(_DWORD *)(switch_action[10] + 12);
  selector = (_DWORD *)switch_action[12];
  if ( *(_DWORD *)(case_table + 60) )
  {
    value_shift = switch_range((int)switch_action, range);
    copy_words8(selector_type, selector);
    next_expected = 0;
    for ( cursor = *(ccm_iterator16 *)make_chunk_iterator(start_buffer, case_table, 0);
          *(_DWORD *)(case_table + 60) > cursor.index00;
          cursor = *(ccm_iterator16 *)next_chunk_iterator(advance_buffer, &cursor) )
    {
      run_start = cursor;
      while ( *(_DWORD *)(case_table + 60) - 1 > cursor.index00 )
      {
        next_cursor = *(ccm_iterator16 *)next_chunk_iterator(next_buffer, &cursor);
        next_first = chunk_entry_first((int)&next_cursor);
        cursor_first = chunk_entry_first((int)&cursor);
        advance_buffer[5] = next_first - cursor_first == 1 << value_shift;
        if ( next_first - cursor_first != 1 << value_shift )
          break;
        cursor_record = chunk_entry_second((int)&cursor);
        next_record = chunk_entry_second((int)&next_cursor);
        advance_buffer[4] = cursor_record == next_record;
        if ( cursor_record != next_record )
          break;
        cursor = next_cursor;
      }
      if ( cursor.index00 - run_start.index00 + 1 <= 2 )
      {
        cursor = run_start;
        single_value = chunk_entry_first((int)&cursor);
        shifted_value = single_value >> value_shift;
        if ( *(_DWORD *)(case_table + 60) - 1 == cursor.index00 && (single_target_record = chunk_entry_second((int)&cursor), falls_into(switch_action, single_target_record)) )
        {
          compare_opcode = 87;
          target_label = default_label;
        }
        else
        {
          compare_opcode = 86;
          cursor_record = chunk_entry_second((int)&cursor);
          target_label = *(_DWORD *)(cursor_record + 12);
        }
        lib_sprintf(comment_text, str_case_0x, shifted_value << value_shift, shifted_value << value_shift);
        compare_node = (int)backend_copy_expression_node(selector);
        single_constant = make_typed_constant(shifted_value, selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)single_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, target_label, &str_default[(comment_text - str_default) & ((target_label == default_label) - 1)]);
        if ( target_label == default_label )
        {
          lib_fputs(case_comment_indent, asm_output);
          lib_fputs(comment_text, asm_output);
          lib_fputs(case_comment_end, asm_output);
        }
        if ( next_expected == shifted_value )
          ++next_expected;
      }
      else
      {
        run_first = chunk_entry_first((int)&run_start);
        shifted_value = run_first >> value_shift;
        if ( next_expected != run_first >> value_shift )
        {
          compare_node = (int)backend_copy_expression_node(selector);
          low_constant = make_typed_constant(shifted_value, selector_type);
          compare_node = (int)make_node(0x58u, compare_node, (unsigned int)low_constant, int_type_header);
          emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, default_label, str_default);
        }
        run_last = chunk_entry_first((int)&cursor);
        shifted_value = run_last >> value_shift;
        if ( *(_DWORD *)(case_table + 60) - 1 == cursor.index00 && (last_target_record = chunk_entry_second((int)&cursor), falls_into(switch_action, last_target_record)) )
        {
          compare_opcode = 89;
          target_label = default_label;
        }
        else
        {
          compare_opcode = 90;
          cursor_record = chunk_entry_second((int)&cursor);
          target_label = *(_DWORD *)(cursor_record + 12);
        }
        run_high_hex = shifted_value << value_shift;
        run_high_text = shifted_value << value_shift;
        run_low_hex = chunk_entry_first((int)&run_start);
        run_low_text = chunk_entry_first((int)&run_start);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_low_text, run_low_hex, run_high_text, run_high_hex);
        compare_node = (int)backend_copy_expression_node(selector);
        run_constant = make_typed_constant(shifted_value, selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)run_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, target_label, &str_default[(comment_text - str_default) & ((target_label == default_label) - 1)]);
        if ( target_label == default_label )
        {
          lib_fputs(cases_comment_indent, asm_output);
          lib_fputs(comment_text, asm_output);
          lib_fputs(cases_comment_end, asm_output);
        }
        next_expected = shifted_value + 1;
      }
    }
    result = default_label;
    if ( target_label != default_label )
    {
      if ( !opt_27 )
        return emit_jump_to_label(branch_always_code, default_label, str_default);
      result = falls_into(switch_action, switch_action[10]);
      if ( !result )
        return emit_jump_to_label(branch_always_code, default_label, str_default);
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
