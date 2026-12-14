#include "compiler_abi.h"
#include "assembly_output.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "switch_strategy.h"
#include "compiler_operators.h"

char *lib_strcpy(char *Destination, const char *Source);
extern char str_default[];
int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_case_0x[];
extern int branch_always_code;
SdsExpression *backend_copy_expression_node(const void *);
extern unsigned int int_type_header[2];
int backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output);
int ccm_new_internal_name_id(void);
extern char str_0x_0x[];
extern char str_cases_0x_to_0x[];

void emit_binary_tree(
        const SdsSourceBranchTable *table,
        const SdsExpression *selector,
        SdsSwitchCaseIterator low,
        SdsSwitchCaseIterator high,
        int default_label,
        unsigned int low_bound,
        unsigned int high_bound,
        int shift)
{
  int cursor_value;
  int previous_value;
  int next_value;
  int run_end_value;
  unsigned int run_first_value;
  unsigned int run_last_value;
  unsigned int compare_value_word;
  SdsExpression *compare_constant;
  unsigned int run_first_for_below;
  unsigned int run_last_for_above;
  int low_case_comment_value;
  int run_first_test;
  unsigned int run_last_compare_word;
  SdsExpression *run_last_constant;
  int high_case_comment_value;
  int range_comment_first;
  int run_jump_comment_first;
  int single_comment_value;
  unsigned int single_check_value_high;
  signed char type_class_high;
  int branch_code_high;
  unsigned int single_check_value_low;
  signed char type_class_low;
  int branch_code_low;
  int high_comment_value;
  int low_comment_value;
  int middle_comment_value;
  signed char type_class_middle;
  int branch_code_middle;
  int range_comment_first_hex;
  int run_jump_comment_first_hex;
  int range_comment_last;
  int run_jump_comment_last;
  unsigned int case_label_high;
  unsigned int case_label_low;
  unsigned int case_label_middle;
  int low_case_comment_hex;
  int high_case_comment_hex;
  int range_comment_last_hex;
  int run_jump_comment_last_hex;
  int single_comment_hex;
  int high_comment_hex;
  int low_comment_hex;
  int middle_comment_hex;
  unsigned int split_low_text;
  unsigned int split_high_text;
  unsigned int above_range_low_text;
  unsigned int above_range_high_text;
  unsigned int below_range_low_text;
  unsigned int below_range_high_text;
  unsigned int bounds_low_text;
  unsigned int bounds_high_text;
  SdsSwitchCaseIterator next_buffer;
  SdsSwitchCaseIterator previous_buffer;
  SdsSwitchCaseIterator middle_buffer;
  char comment_text[68];
  int has_below;
  int above_kind;
  unsigned int below_low_bound;
  unsigned int above_high_bound;
  SdsSwitchCaseIterator neighbour;
  int auxiliary_output;
  SdsTypeHeader selector_type;
  SdsSwitchCaseIterator run_last;
  int above_done;
  SdsSwitchCaseIterator run_first;
  unsigned int above_low_bound;
  unsigned int below_high_bound;
  int below_label;
  int above_label;
  SdsExpression *compare_node;
  const SdsSourceFlowBlock *neighbor_target;
  const SdsSourceFlowBlock *case_target;

  run_last = *make_chunk_iterator(&middle_buffer, table, (low.case_index + high.case_index) >> 1);
  for ( run_first = run_last; run_first.case_index > low.case_index; run_first = neighbour )
  {
    neighbour = *previous_chunk_iterator(&previous_buffer, &run_first);
    cursor_value = switch_case_value(&run_first);
    previous_value = switch_case_value(&neighbour);
    if ( cursor_value - previous_value != 1 << shift )
      break;
    case_target = switch_case_target(&run_first);
    neighbor_target = switch_case_target(&neighbour);
    if ( neighbor_target != case_target )
      break;
  }
  while ( run_last.case_index < high.case_index )
  {
    neighbour = *next_chunk_iterator(&next_buffer, &run_last);
    next_value = switch_case_value(&neighbour);
    run_end_value = switch_case_value(&run_last);
    if ( next_value - run_end_value != 1 << shift )
      break;
    case_target = switch_case_target(&run_last);
    neighbor_target = switch_case_target(&neighbour);
    if ( neighbor_target != case_target )
      break;
    run_last = neighbour;
  }
  above_label = default_label;
  below_label = default_label;
  lib_strcpy(comment_text, str_default);
  has_below = run_first.case_index != low.case_index;
  if ( run_last.case_index == high.case_index )
    above_kind = 0;
  else
    above_kind = 2;
  run_first_value = switch_case_value(&run_first);
  if ( run_first_value >> shift == low_bound && (run_last_value = switch_case_value(&run_last), run_last_value >> shift == high_bound) )
  {
    if ( high_bound == -1 )
      bounds_high_text = -1;
    else
      bounds_high_text = high_bound << shift;
    if ( low_bound == -1 )
      bounds_low_text = -1;
    else
      bounds_low_text = low_bound << shift;
    lib_sprintf(comment_text, str_case_0x, bounds_low_text, bounds_high_text);
    case_target = switch_case_target(&run_first);
    emit_jump_to_label(branch_always_code, case_target->emission_label, comment_text);
    return;
  }
  else
  {
    compare_node = backend_copy_expression_node(selector);
    selector_type = compare_node->type_header;
    compare_value_word = switch_case_value(&run_first);
    compare_constant = make_typed_constant(compare_value_word >> shift, &selector_type);
    compare_node = make_binary_node(EXPR_LESS, compare_node, compare_constant, int_type_header);
    below_low_bound = low_bound;
    run_first_for_below = switch_case_value(&run_first);
    below_high_bound = run_first_for_below >> shift;
    if ( run_first_for_below >> shift )
      --below_high_bound;
    if ( below_high_bound <= below_low_bound )
      below_high_bound = below_low_bound;
    run_last_for_above = switch_case_value(&run_last);
    above_low_bound = run_last_for_above >> shift;
    if ( run_last_for_above >> shift != -1 )
      ++above_low_bound;
    above_high_bound = high_bound;
    if ( high_bound <= above_low_bound )
      above_low_bound = above_high_bound;
    if ( run_last.case_index == run_first.case_index )
    {
      single_comment_hex = switch_case_value(&run_first);
      single_comment_value = switch_case_value(&run_first);
      lib_sprintf(comment_text, str_case_0x, single_comment_value, single_comment_hex);
      switch ( above_kind + has_below )
      {
        case 0:
          compare_node->opcode = EXPR_NOT_EQUAL;
          emit_conditional_branch(&compare_node->type_header, default_label, str_default);
          case_target = switch_case_target(&run_first);
          emit_jump_to_label(branch_always_code, case_target->emission_label, comment_text);
          break;
        case 1:
          if ( above_high_bound == above_low_bound && (single_check_value_high = switch_case_value(&run_first), single_check_value_high >> shift == above_low_bound) )
          {
            compare_node->opcode = EXPR_EQUAL;
            case_target = switch_case_target(&run_first);
            emit_conditional_branch(&compare_node->type_header, case_target->emission_label, comment_text);
          }
          else
          {
            compare_node->opcode = EXPR_GREATER;
            emit_conditional_branch(&compare_node->type_header, default_label, str_default);
            case_target = switch_case_target(&run_first);
            case_label_high = case_target->emission_label;
            switch_case_value(&run_first);
            type_class_high = backend_type_class(&selector_type);
            branch_code_high = backend_lower_condition_selector(EXPR_EQUAL, type_class_high, &auxiliary_output);
            emit_jump_to_label(branch_code_high, case_label_high, comment_text);
          }
          SdsSwitchCaseIterator end;
          previous_chunk_iterator(&end, &run_first);
          emit_binary_tree(table, selector, low, end, default_label,
                           below_low_bound, below_high_bound, shift);
          break;
        case 2:
          if ( below_high_bound == below_low_bound && (single_check_value_low = switch_case_value(&run_first), single_check_value_low >> shift == below_low_bound) )
          {
            compare_node->opcode = EXPR_EQUAL;
            case_target = switch_case_target(&run_first);
            emit_conditional_branch(&compare_node->type_header, case_target->emission_label, comment_text);
          }
          else
          {
            emit_conditional_branch(&compare_node->type_header, default_label, str_default);
            case_target = switch_case_target(&run_first);
            case_label_low = case_target->emission_label;
            switch_case_value(&run_first);
            type_class_low = backend_type_class(&selector_type);
            branch_code_low = backend_lower_condition_selector(EXPR_EQUAL, type_class_low, &auxiliary_output);
            emit_jump_to_label(branch_code_low, case_label_low, comment_text);
          }
          SdsSwitchCaseIterator start;
          next_chunk_iterator(&start, &run_last);
          emit_binary_tree(table, selector, start, high, default_label,
                           above_low_bound, above_high_bound, shift);
          break;
        case 3:
          above_done = 0;
          if ( below_high_bound == below_low_bound )
          {
            low_comment_hex = switch_case_value(&low);
            low_comment_value = switch_case_value(&low);
            lib_sprintf(comment_text, str_case_0x, low_comment_value, low_comment_hex);
            case_target = switch_case_target(&low);
            emit_conditional_branch(&compare_node->type_header, case_target->emission_label, comment_text);
          }
          else if ( above_high_bound == above_low_bound )
          {
            compare_node->opcode = EXPR_GREATER;
            high_comment_hex = switch_case_value(&high);
            high_comment_value = switch_case_value(&high);
            lib_sprintf(comment_text, str_case_0x, high_comment_value, high_comment_hex);
            case_target = switch_case_target(&high);
            emit_conditional_branch(&compare_node->type_header, case_target->emission_label, comment_text);
            above_done = 1;
          }
          else
          {
            below_label = ccm_new_internal_name_id();
            if ( below_high_bound == -1 )
              split_high_text = -1;
            else
              split_high_text = below_high_bound << shift;
            if ( below_low_bound == -1 )
              split_low_text = -1;
            else
              split_low_text = below_low_bound << shift;
            lib_sprintf(comment_text, str_0x_0x, split_low_text, split_high_text);
            emit_conditional_branch(&compare_node->type_header, below_label, comment_text);
          }
          middle_comment_hex = switch_case_value(&run_first);
          middle_comment_value = switch_case_value(&run_first);
          lib_sprintf(comment_text, str_case_0x, middle_comment_value, middle_comment_hex);
          case_target = switch_case_target(&run_first);
          case_label_middle = case_target->emission_label;
          switch_case_value(&run_first);
          type_class_middle = backend_type_class(&selector_type);
          branch_code_middle = backend_lower_condition_selector(EXPR_EQUAL, type_class_middle, &auxiliary_output);
          emit_jump_to_label(branch_code_middle, case_label_middle, comment_text);
          if ( !above_done )
          {
            SdsSwitchCaseIterator start;
            next_chunk_iterator(&start, &run_last);
            emit_binary_tree(table, selector, start, high, default_label,
                             above_low_bound, above_high_bound, shift);
          }
          if ( below_high_bound != below_low_bound )
          {
            if ( !above_done )
              put_internal_label_line(below_label);
            SdsSwitchCaseIterator end;
            previous_chunk_iterator(&end, &run_first);
            emit_binary_tree(table, selector, low, end, default_label,
                             below_low_bound, below_high_bound, shift);
          }
          break;
        default:
          break;
      }
    }
    else
    {
      if ( has_below )
      {
        if ( below_high_bound == below_low_bound )
        {
          case_target = switch_case_target(&low);
          below_label = case_target->emission_label;
          low_case_comment_hex = switch_case_value(&low);
          low_case_comment_value = switch_case_value(&low);
          lib_sprintf(comment_text, str_case_0x, low_case_comment_value, low_case_comment_hex);
          has_below = 0;
        }
        else
        {
          below_label = ccm_new_internal_name_id();
          if ( below_high_bound == -1 )
            below_range_high_text = -1;
          else
            below_range_high_text = below_high_bound << shift;
          if ( below_low_bound == -1 )
            below_range_low_text = -1;
          else
            below_range_low_text = below_low_bound << shift;
          lib_sprintf(comment_text, str_0x_0x, below_range_low_text, below_range_high_text);
        }
      }
      run_first_test = switch_case_value(&run_first);
      if ( run_first_test != low_bound )
        emit_conditional_branch(&compare_node->type_header, below_label, comment_text);
      compare_node = backend_copy_expression_node(selector);
      run_last_compare_word = switch_case_value(&run_last);
      run_last_constant = make_typed_constant(run_last_compare_word >> shift, &selector_type);
      compare_node = make_binary_node(EXPR_GREATER, compare_node, run_last_constant, int_type_header);
      lib_strcpy(comment_text, str_default);
      if ( above_kind )
      {
        if ( above_high_bound == above_low_bound )
        {
          case_target = switch_case_target(&high);
          above_label = case_target->emission_label;
          high_case_comment_hex = switch_case_value(&high);
          high_case_comment_value = switch_case_value(&high);
          lib_sprintf(comment_text, str_case_0x, high_case_comment_value, high_case_comment_hex);
          above_kind = 0;
        }
        else if ( has_below )
        {
          above_label = ccm_new_internal_name_id();
          if ( above_high_bound == -1 )
            above_range_high_text = -1;
          else
            above_range_high_text = above_high_bound << shift;
          if ( above_low_bound == -1 )
            above_range_low_text = -1;
          else
            above_range_low_text = above_low_bound << shift;
          lib_sprintf(comment_text, str_0x_0x, above_range_low_text, above_range_high_text);
        }
        else
        {
          case_target = switch_case_target(&run_first);
          above_label = case_target->emission_label;
          range_comment_last_hex = switch_case_value(&run_last);
          range_comment_last = switch_case_value(&run_last);
          range_comment_first_hex = switch_case_value(&run_first);
          range_comment_first = switch_case_value(&run_first);
          lib_sprintf(comment_text, str_cases_0x_to_0x, range_comment_first, range_comment_first_hex, range_comment_last, range_comment_last_hex);
          above_kind = -above_kind;
          compare_node->opcode = EXPR_LESS_EQUAL;
        }
      }
      if ((unsigned int)switch_case_value(&run_last) != high_bound)
        emit_conditional_branch(&compare_node->type_header, above_label, comment_text);
      if ( above_kind >= 0 )
      {
        run_jump_comment_last_hex = switch_case_value(&run_last);
        run_jump_comment_last = switch_case_value(&run_last);
        run_jump_comment_first_hex = switch_case_value(&run_first);
        run_jump_comment_first = switch_case_value(&run_first);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_jump_comment_first, run_jump_comment_first_hex, run_jump_comment_last, run_jump_comment_last_hex);
        case_target = switch_case_target(&run_first);
        emit_jump_to_label(branch_always_code, case_target->emission_label, comment_text);
      }
      if ( has_below )
      {
        put_internal_label_line(below_label);
        SdsSwitchCaseIterator end;
        previous_chunk_iterator(&end, &run_first);
        emit_binary_tree(table, selector, low, end, default_label,
                         below_low_bound, below_high_bound, shift);
      }
      if ( above_kind )
      {
        if ( above_kind > 0 )
          put_internal_label_line(above_label);
        SdsSwitchCaseIterator start;
        next_chunk_iterator(&start, &run_last);
        emit_binary_tree(table, selector, start, high, default_label,
                         above_low_bound, above_high_bound, shift);
      }
    }
  }
}
