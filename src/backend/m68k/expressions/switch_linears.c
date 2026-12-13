#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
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
extern int __cdecl switch_range(int, unsigned int *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int);
extern unsigned int *__cdecl next_chunk_iterator(unsigned int *, unsigned int *);
extern int __cdecl chunk_entry_first(int);
extern int __cdecl chunk_entry_second(int);
extern int __cdecl falls_into(unsigned int *, int);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_case_0x[];
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
extern int __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char case_comment_indent[];
extern FILE *asm_output;
extern char case_comment_end[];
extern char str_cases_0x_to_0x[];
extern char cases_comment_indent[];
extern char cases_comment_end[];
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
int __cdecl switch_linears(unsigned int case_table, unsigned int *switch_action, unsigned int *range);

int __cdecl switch_linears(unsigned int case_table, unsigned int *switch_action, unsigned int *range)
{
  int result;
  int next_first;
  int cursor_first;
  unsigned int run_first;
  SdsExpression *low_constant;
  unsigned int run_last;
  int last_target_record;
  int run_low_text;
  SdsExpression *run_constant;
  unsigned int single_value;
  int single_target_record;
  SdsExpression *single_constant;
  int run_low_hex;
  unsigned int run_high_text;
  unsigned int run_high_hex;
  int advance_buffer[6];
  int next_buffer[4];
  unsigned int start_buffer[4];
  int next_record;
  int cursor_record;
  int target_label;
  char comment_text[68];
  unsigned int shifted_value;
  ccm_iterator16 cursor;
  int default_label;
  unsigned int *selector;
  unsigned int selector_type[2];
  ccm_iterator16 next_cursor;
  ccm_iterator16 run_start;
  int next_expected;
  unsigned char compare_opcode;
  int compare_node;
  int value_shift;

  default_label = *(unsigned int *)(switch_action[10] + 12);
  selector = (unsigned int *)switch_action[12];
  if ( *(unsigned int *)(case_table + 60) )
  {
    value_shift = switch_range((int)switch_action, range);
    copy_words8(selector_type, selector);
    next_expected = 0;
    for ( cursor = *(ccm_iterator16 *)make_chunk_iterator(start_buffer, case_table, 0);
          *(unsigned int *)(case_table + 60) > cursor.index00;
          cursor = *(ccm_iterator16 *)next_chunk_iterator(advance_buffer, &cursor) )
    {
      run_start = cursor;
      while ( *(unsigned int *)(case_table + 60) - 1 > cursor.index00 )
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
        if ( *(unsigned int *)(case_table + 60) - 1 == cursor.index00 && (single_target_record = chunk_entry_second((int)&cursor), falls_into(switch_action, single_target_record)) )
        {
          compare_opcode = 87;
          target_label = default_label;
        }
        else
        {
          compare_opcode = 86;
          cursor_record = chunk_entry_second((int)&cursor);
          target_label = *(unsigned int *)(cursor_record + 12);
        }
        lib_sprintf(comment_text, str_case_0x, shifted_value << value_shift, shifted_value << value_shift);
        compare_node = (int)backend_copy_expression_node(selector);
        single_constant = make_typed_constant(shifted_value, selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)single_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeader *)compare_node, target_label, &str_default[(comment_text - str_default) & ((target_label == default_label) - 1)]);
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
          compare_node = (int)make_node(EXPR_LESS, compare_node, (unsigned int)low_constant, int_type_header);
          emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
        }
        run_last = chunk_entry_first((int)&cursor);
        shifted_value = run_last >> value_shift;
        if ( *(unsigned int *)(case_table + 60) - 1 == cursor.index00 && (last_target_record = chunk_entry_second((int)&cursor), falls_into(switch_action, last_target_record)) )
        {
          compare_opcode = 89;
          target_label = default_label;
        }
        else
        {
          compare_opcode = 90;
          cursor_record = chunk_entry_second((int)&cursor);
          target_label = *(unsigned int *)(cursor_record + 12);
        }
        run_high_hex = shifted_value << value_shift;
        run_high_text = shifted_value << value_shift;
        run_low_hex = chunk_entry_first((int)&run_start);
        run_low_text = chunk_entry_first((int)&run_start);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_low_text, run_low_hex, run_high_text, run_high_hex);
        compare_node = (int)backend_copy_expression_node(selector);
        run_constant = make_typed_constant(shifted_value, selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)run_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeader *)compare_node, target_label, &str_default[(comment_text - str_default) & ((target_label == default_label) - 1)]);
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
      if ( !compiler_options.fold_branches )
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
