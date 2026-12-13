#include "compiler_abi.h"
#include "switch_strategy.h"
#include "options_file.h"
#include "compiler_operators.h"

int switch_range(int, unsigned int *);
int falls_into(unsigned int *, int);
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_case_0x[];
SdsExpression *backend_copy_expression_node(const void *);
int make_typed_constant(int value, const SdsTypeHeader *type);
SdsExpression *make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
int emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
int lib_fputs(const char *Buffer, FILE *Stream);
extern char case_comment_indent[];
extern FILE *asm_output;
extern char case_comment_end[];
extern char str_cases_0x_to_0x[];
extern char cases_comment_indent[];
extern char cases_comment_end[];
int emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
int switch_linears(SdsSourceBranchTable *case_table, SdsSourceFlowBlock *switch_action, unsigned int *range)
{
  int result;
  int next_first;
  int cursor_first;
  unsigned int run_first;
  SdsExpression *low_constant;
  unsigned int run_last;
  const SdsSourceFlowBlock *last_target_record;
  int run_low_text;
  SdsExpression *run_constant;
  unsigned int single_value;
  const SdsSourceFlowBlock *single_target_record;
  SdsExpression *single_constant;
  int run_low_hex;
  unsigned int run_high_text;
  unsigned int run_high_hex;
  SdsSwitchCaseIterator advance_buffer;
  SdsSwitchCaseIterator next_buffer;
  SdsSwitchCaseIterator start_buffer;
  const SdsSourceFlowBlock *next_record;
  const SdsSourceFlowBlock *cursor_record;
  int target_label;
  char comment_text[68];
  unsigned int shifted_value;
  SdsSwitchCaseIterator cursor;
  int default_label;
  SdsExpression *selector;
  SdsTypeHeader selector_type;
  SdsSwitchCaseIterator next_cursor;
  SdsSwitchCaseIterator run_start;
  int next_expected;
  unsigned char compare_opcode;
  int compare_node;
  int value_shift;

  default_label = switch_action->branch_target->emission_label;
  selector = switch_action->branch_expression;
  if ( case_table->sorted_case_count )
  {
    value_shift = switch_range((int)switch_action, range);
    selector_type = selector->type_header;
    next_expected = 0;
    for ( cursor = *make_chunk_iterator(&start_buffer, case_table, 0);
          case_table->sorted_case_count > cursor.case_index;
          cursor = *next_chunk_iterator(&advance_buffer, &cursor) )
    {
      run_start = cursor;
      while ( case_table->sorted_case_count - 1 > cursor.case_index )
      {
        next_cursor = *next_chunk_iterator(&next_buffer, &cursor);
        next_first = switch_case_value(&next_cursor);
        cursor_first = switch_case_value(&cursor);
        if ( next_first - cursor_first != 1 << value_shift )
          break;
        cursor_record = switch_case_target(&cursor);
        next_record = switch_case_target(&next_cursor);
        if ( cursor_record != next_record )
          break;
        cursor = next_cursor;
      }
      if ( cursor.case_index - run_start.case_index + 1 <= 2 )
      {
        cursor = run_start;
        single_value = switch_case_value(&cursor);
        shifted_value = single_value >> value_shift;
        if ( case_table->sorted_case_count - 1 == cursor.case_index && (single_target_record = switch_case_target(&cursor), falls_into((unsigned int *)switch_action, (int)single_target_record)) )
        {
          compare_opcode = EXPR_NOT_EQUAL;
          target_label = default_label;
        }
        else
        {
          compare_opcode = EXPR_EQUAL;
          cursor_record = switch_case_target(&cursor);
          target_label = cursor_record->emission_label;
        }
        lib_sprintf(comment_text, str_case_0x, shifted_value << value_shift, shifted_value << value_shift);
        compare_node = (int)backend_copy_expression_node(selector);
        single_constant = (SdsExpression *)make_typed_constant(shifted_value, &selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)single_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeader *)compare_node, target_label, target_label == default_label ? str_default : comment_text);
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
        run_first = switch_case_value(&run_start);
        shifted_value = run_first >> value_shift;
        if ( next_expected != run_first >> value_shift )
        {
          compare_node = (int)backend_copy_expression_node(selector);
          low_constant = (SdsExpression *)make_typed_constant(shifted_value, &selector_type);
          compare_node = (int)make_node(EXPR_LESS, compare_node, (unsigned int)low_constant, int_type_header);
          emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
        }
        run_last = switch_case_value(&cursor);
        shifted_value = run_last >> value_shift;
        if ( case_table->sorted_case_count - 1 == cursor.case_index && (last_target_record = switch_case_target(&cursor), falls_into((unsigned int *)switch_action, (int)last_target_record)) )
        {
          compare_opcode = EXPR_GREATER;
          target_label = default_label;
        }
        else
        {
          compare_opcode = EXPR_LESS_EQUAL;
          cursor_record = switch_case_target(&cursor);
          target_label = cursor_record->emission_label;
        }
        run_high_hex = shifted_value << value_shift;
        run_high_text = shifted_value << value_shift;
        run_low_hex = switch_case_value(&run_start);
        run_low_text = switch_case_value(&run_start);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_low_text, run_low_hex, run_high_text, run_high_hex);
        compare_node = (int)backend_copy_expression_node(selector);
        run_constant = (SdsExpression *)make_typed_constant(shifted_value, &selector_type);
        compare_node = (int)make_node(compare_opcode, compare_node, (unsigned int)run_constant, int_type_header);
        emit_conditional_branch((SdsTypeHeader *)compare_node, target_label, target_label == default_label ? str_default : comment_text);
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
      result = falls_into((unsigned int *)switch_action, (int)switch_action->branch_target);
      if ( !result )
        return emit_jump_to_label(branch_always_code, default_label, str_default);
    }
  }
  else
  {
    result = falls_into((unsigned int *)switch_action, (int)switch_action->branch_target);
    if ( !result )
      return emit_jump_to_label(branch_always_code, default_label, str_default);
  }
  return result;
}
