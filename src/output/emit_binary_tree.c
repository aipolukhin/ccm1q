#include "compiler_abi.h"
#include "switch_strategy.h"
#include "compiler_operators.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_default[];
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_case_0x[];
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source);
extern int branch_always_code;
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
extern int __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output);
extern int ccm_new_internal_name_id();
extern char str_0x_0x[];
extern int __cdecl put_internal_label_line(unsigned int);
extern char str_cases_0x_to_0x[];

int __cdecl emit_binary_tree(
        unsigned int switch_info,
        const void *selector,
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
  int result;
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
  int below_default_run;
  int above_default_run;
  int below_default_one;
  int above_default_two;
  int above_default_three;
  int below_default_three;
  int range_comment_first_hex;
  int run_jump_comment_first_hex;
  unsigned int below_low_bound_run;
  unsigned int above_low_bound_run;
  unsigned int below_low_bound_one;
  unsigned int above_low_bound_two;
  unsigned int above_low_bound_three;
  unsigned int below_low_bound_three;
  int range_comment_last;
  int run_jump_comment_last;
  unsigned int below_high_bound_run;
  unsigned int above_high_bound_run;
  unsigned int case_label_high;
  unsigned int below_high_bound_one;
  unsigned int case_label_low;
  unsigned int above_high_bound_two;
  unsigned int case_label_middle;
  unsigned int above_high_bound_three;
  unsigned int below_high_bound_three;
  int low_case_comment_hex;
  int high_case_comment_hex;
  int range_comment_last_hex;
  int run_jump_comment_last_hex;
  int below_shift_run;
  int above_shift_run;
  int single_comment_hex;
  int below_shift_one;
  int above_shift_two;
  int high_comment_hex;
  int low_comment_hex;
  int middle_comment_hex;
  int above_shift_three;
  int below_shift_three;
  SdsSwitchCaseIterator below_buffer_three;
  SdsSwitchCaseIterator above_buffer_three;
  unsigned int split_low_text;
  unsigned int split_high_text;
  SdsSwitchCaseIterator above_buffer_two;
  SdsSwitchCaseIterator below_buffer_one;
  SdsSwitchCaseIterator above_buffer_run;
  SdsSwitchCaseIterator below_buffer_run;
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
  int compare_node;
  int neighbour_label;
  int case_entry;
  SdsSwitchCaseIterator above_low_run;
  SdsSwitchCaseIterator above_low_two;
  SdsSwitchCaseIterator above_low_three;
  SdsSwitchCaseIterator below_high_run;
  SdsSwitchCaseIterator above_high_run;
  SdsSwitchCaseIterator below_high_one;
  SdsSwitchCaseIterator above_high_two;
  SdsSwitchCaseIterator above_high_three;
  SdsSwitchCaseIterator below_high_three;

  run_last = *make_chunk_iterator(&middle_buffer, switch_info, (low.case_index + high.case_index) >> 1);
  for ( run_first = run_last; run_first.case_index > low.case_index; run_first = neighbour )
  {
    neighbour = *previous_chunk_iterator(&previous_buffer, &run_first);
    cursor_value = switch_case_value(&run_first);
    previous_value = switch_case_value(&neighbour);
    if ( cursor_value - previous_value != 1 << shift )
      break;
    case_entry = switch_case_target(&run_first);
    neighbour_label = switch_case_target(&neighbour);
    if ( neighbour_label != case_entry )
      break;
  }
  while ( run_last.case_index < high.case_index )
  {
    neighbour = *next_chunk_iterator(&next_buffer, &run_last);
    next_value = switch_case_value(&neighbour);
    run_end_value = switch_case_value(&run_last);
    if ( next_value - run_end_value != 1 << shift )
      break;
    case_entry = switch_case_target(&run_last);
    neighbour_label = switch_case_target(&neighbour);
    if ( neighbour_label != case_entry )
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
    case_entry = switch_case_target(&run_first);
    return emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
  }
  else
  {
    compare_node = (int)backend_copy_expression_node(selector);
    copy_words8(&selector_type, (unsigned int *)compare_node);
    compare_value_word = switch_case_value(&run_first);
    compare_constant = make_typed_constant(compare_value_word >> shift, &selector_type);
    compare_node = (int)make_node(EXPR_LESS, compare_node, (unsigned int)compare_constant, int_type_header);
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
          *(unsigned char *)(compare_node + 10) = 87;
          emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
          case_entry = switch_case_target(&run_first);
          result = emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
          break;
        case 1:
          if ( above_high_bound == above_low_bound && (single_check_value_high = switch_case_value(&run_first), single_check_value_high >> shift == above_low_bound) )
          {
            *(unsigned char *)(compare_node + 10) = 86;
            case_entry = switch_case_target(&run_first);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else
          {
            *(unsigned char *)(compare_node + 10) = 89;
            emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
            case_entry = switch_case_target(&run_first);
            case_label_high = *(unsigned int *)(case_entry + 12);
            switch_case_value(&run_first);
            type_class_high = backend_type_class(&selector_type);
            branch_code_high = backend_lower_condition_selector(86, type_class_high, &auxiliary_output);
            emit_jump_to_label(branch_code_high, case_label_high, comment_text);
          }
          below_shift_one = shift;
          below_high_bound_one = below_high_bound;
          below_low_bound_one = below_low_bound;
          below_default_one = default_label;
          below_high_one = *previous_chunk_iterator(&below_buffer_one, &run_first);
          result = emit_binary_tree(switch_info, selector, low, below_high_one, below_default_one, below_low_bound_one, below_high_bound_one, below_shift_one);
          break;
        case 2:
          if ( below_high_bound == below_low_bound && (single_check_value_low = switch_case_value(&run_first), single_check_value_low >> shift == below_low_bound) )
          {
            *(unsigned char *)(compare_node + 10) = 86;
            case_entry = switch_case_target(&run_first);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else
          {
            emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
            case_entry = switch_case_target(&run_first);
            case_label_low = *(unsigned int *)(case_entry + 12);
            switch_case_value(&run_first);
            type_class_low = backend_type_class(&selector_type);
            branch_code_low = backend_lower_condition_selector(86, type_class_low, &auxiliary_output);
            emit_jump_to_label(branch_code_low, case_label_low, comment_text);
          }
          above_shift_two = shift;
          above_high_bound_two = above_high_bound;
          above_low_bound_two = above_low_bound;
          above_default_two = default_label;
          above_high_two = high;
          above_low_two = *next_chunk_iterator(&above_buffer_two, &run_last);
          result = emit_binary_tree(switch_info, selector, above_low_two, above_high_two, above_default_two, above_low_bound_two, above_high_bound_two, above_shift_two);
          break;
        case 3:
          above_done = 0;
          if ( below_high_bound == below_low_bound )
          {
            low_comment_hex = switch_case_value(&low);
            low_comment_value = switch_case_value(&low);
            lib_sprintf(comment_text, str_case_0x, low_comment_value, low_comment_hex);
            case_entry = switch_case_target(&low);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else if ( above_high_bound == above_low_bound )
          {
            *(unsigned char *)(compare_node + 10) = 89;
            high_comment_hex = switch_case_value(&high);
            high_comment_value = switch_case_value(&high);
            lib_sprintf(comment_text, str_case_0x, high_comment_value, high_comment_hex);
            case_entry = switch_case_target(&high);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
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
            emit_conditional_branch((SdsTypeHeader *)compare_node, below_label, comment_text);
          }
          middle_comment_hex = switch_case_value(&run_first);
          middle_comment_value = switch_case_value(&run_first);
          lib_sprintf(comment_text, str_case_0x, middle_comment_value, middle_comment_hex);
          case_entry = switch_case_target(&run_first);
          case_label_middle = *(unsigned int *)(case_entry + 12);
          switch_case_value(&run_first);
          type_class_middle = backend_type_class(&selector_type);
          branch_code_middle = backend_lower_condition_selector(86, type_class_middle, &auxiliary_output);
          emit_jump_to_label(branch_code_middle, case_label_middle, comment_text);
          if ( !above_done )
          {
            above_shift_three = shift;
            above_high_bound_three = above_high_bound;
            above_low_bound_three = above_low_bound;
            above_default_three = default_label;
            above_high_three = high;
            above_low_three = *next_chunk_iterator(&above_buffer_three, &run_last);
            emit_binary_tree(switch_info, selector, above_low_three, above_high_three, above_default_three, above_low_bound_three, above_high_bound_three, above_shift_three);
          }
          result = below_low_bound;
          if ( below_high_bound != below_low_bound )
          {
            if ( !above_done )
              put_internal_label_line(below_label);
            below_shift_three = shift;
            below_high_bound_three = below_high_bound;
            below_low_bound_three = below_low_bound;
            below_default_three = default_label;
            below_high_three = *previous_chunk_iterator(&below_buffer_three, &run_first);
            result = emit_binary_tree(switch_info, selector, low, below_high_three, below_default_three, below_low_bound_three, below_high_bound_three, below_shift_three);
          }
          break;
        default:
          result = above_kind + has_below;
          break;
      }
    }
    else
    {
      if ( has_below )
      {
        if ( below_high_bound == below_low_bound )
        {
          case_entry = switch_case_target(&low);
          below_label = *(unsigned int *)(case_entry + 12);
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
        emit_conditional_branch((SdsTypeHeader *)compare_node, below_label, comment_text);
      compare_node = (int)backend_copy_expression_node(selector);
      run_last_compare_word = switch_case_value(&run_last);
      run_last_constant = make_typed_constant(run_last_compare_word >> shift, &selector_type);
      compare_node = (int)make_node(EXPR_GREATER, compare_node, (unsigned int)run_last_constant, int_type_header);
      lib_strcpy(comment_text, str_default);
      if ( above_kind )
      {
        if ( above_high_bound == above_low_bound )
        {
          case_entry = switch_case_target(&high);
          above_label = *(unsigned int *)(case_entry + 12);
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
          case_entry = switch_case_target(&run_first);
          above_label = *(unsigned int *)(case_entry + 12);
          range_comment_last_hex = switch_case_value(&run_last);
          range_comment_last = switch_case_value(&run_last);
          range_comment_first_hex = switch_case_value(&run_first);
          range_comment_first = switch_case_value(&run_first);
          lib_sprintf(comment_text, str_cases_0x_to_0x, range_comment_first, range_comment_first_hex, range_comment_last, range_comment_last_hex);
          above_kind = -above_kind;
          *(unsigned char *)(compare_node + 10) = 90;
        }
      }
      result = switch_case_value(&run_last);
      if ( result != high_bound )
        result = emit_conditional_branch((SdsTypeHeader *)compare_node, above_label, comment_text);
      if ( above_kind >= 0 )
      {
        run_jump_comment_last_hex = switch_case_value(&run_last);
        run_jump_comment_last = switch_case_value(&run_last);
        run_jump_comment_first_hex = switch_case_value(&run_first);
        run_jump_comment_first = switch_case_value(&run_first);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_jump_comment_first, run_jump_comment_first_hex, run_jump_comment_last, run_jump_comment_last_hex);
        case_entry = switch_case_target(&run_first);
        result = emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
      }
      if ( has_below )
      {
        put_internal_label_line(below_label);
        below_shift_run = shift;
        below_high_bound_run = below_high_bound;
        below_low_bound_run = below_low_bound;
        below_default_run = default_label;
        below_high_run = *previous_chunk_iterator(&below_buffer_run, &run_first);
        result = emit_binary_tree(switch_info, selector, low, below_high_run, below_default_run, below_low_bound_run, below_high_bound_run, below_shift_run);
      }
      if ( above_kind )
      {
        if ( above_kind > 0 )
          put_internal_label_line(above_label);
        above_shift_run = shift;
        above_high_bound_run = above_high_bound;
        above_low_bound_run = above_low_bound;
        above_default_run = default_label;
        above_high_run = high;
        above_low_run = *next_chunk_iterator(&above_buffer_run, &run_last);
        return emit_binary_tree(switch_info, selector, above_low_run, above_high_run, above_default_run, above_low_bound_run, above_high_bound_run, above_shift_run);
      }
    }
  }
  return result;
}
