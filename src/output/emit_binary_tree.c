#include "compiler_abi.h"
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
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int);
extern unsigned int *__cdecl previous_chunk_iterator(unsigned int *, unsigned int *);
extern int __cdecl chunk_entry_first(int);
extern int __cdecl chunk_entry_second(int);
extern unsigned int *__cdecl next_chunk_iterator(unsigned int *, unsigned int *);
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
int __cdecl emit_binary_tree(unsigned int switch_info, const void *selector, ccm_iterator16 low, ccm_iterator16 high, int default_label, unsigned int low_bound, unsigned int high_bound, int shift);

int __cdecl emit_binary_tree(
        unsigned int switch_info,
        const void *selector,
        ccm_iterator16 low,
        ccm_iterator16 high,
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
  char below_buffer_three[16];
  int above_buffer_three[4];
  unsigned int split_low_text;
  unsigned int split_high_text;
  int above_buffer_two[4];
  char below_buffer_one[16];
  int above_buffer_run[4];
  char below_buffer_run[16];
  unsigned int above_range_low_text;
  unsigned int above_range_high_text;
  unsigned int below_range_low_text;
  unsigned int below_range_high_text;
  unsigned int bounds_low_text;
  unsigned int bounds_high_text;
  int next_same_label;
  int next_consecutive;
  unsigned int next_buffer[6];
  char previous_buffer[16];
  unsigned int middle_buffer[4];
  char comment_text[68];
  int has_below;
  int above_kind;
  unsigned int below_low_bound;
  unsigned int above_high_bound;
  ccm_iterator16 neighbour;
  int auxiliary_output;
  SdsTypeHeader selector_type;
  ccm_iterator16 run_last;
  int above_done;
  ccm_iterator16 run_first;
  unsigned int above_low_bound;
  unsigned int below_high_bound;
  int below_label;
  int above_label;
  int compare_node;
  int neighbour_label;
  int case_entry;
  ccm_iterator16 above_low_run; // 0:^8.16
  ccm_iterator16 above_low_two; // 0:^8.16
  ccm_iterator16 above_low_three; // 0:^8.16
  ccm_iterator16 below_high_run; // 0:^18.16
  ccm_iterator16 above_high_run; // 0:^18.16
  ccm_iterator16 below_high_one; // 0:^18.16
  ccm_iterator16 above_high_two; // 0:^18.16
  ccm_iterator16 above_high_three; // 0:^18.16
  ccm_iterator16 below_high_three; // 0:^18.16

  run_last = *(ccm_iterator16 *)make_chunk_iterator(middle_buffer, switch_info, (low.index00 + high.index00) >> 1);
  for ( run_first = run_last; run_first.index00 > low.index00; run_first = neighbour )
  {
    neighbour = *(ccm_iterator16 *)previous_chunk_iterator((unsigned int *)previous_buffer, &run_first);
    cursor_value = chunk_entry_first((int)&run_first);
    previous_value = chunk_entry_first((int)&neighbour);
    next_buffer[5] = cursor_value - previous_value == 1 << shift;
    if ( cursor_value - previous_value != 1 << shift )
      break;
    case_entry = chunk_entry_second((int)&run_first);
    neighbour_label = chunk_entry_second((int)&neighbour);
    next_buffer[4] = neighbour_label == case_entry;
    if ( neighbour_label != case_entry )
      break;
  }
  while ( run_last.index00 < high.index00 )
  {
    neighbour = *(ccm_iterator16 *)next_chunk_iterator(next_buffer, &run_last);
    next_value = chunk_entry_first((int)&neighbour);
    run_end_value = chunk_entry_first((int)&run_last);
    next_consecutive = next_value - run_end_value == 1 << shift;
    if ( next_value - run_end_value != 1 << shift )
      break;
    case_entry = chunk_entry_second((int)&run_last);
    neighbour_label = chunk_entry_second((int)&neighbour);
    next_same_label = neighbour_label == case_entry;
    if ( neighbour_label != case_entry )
      break;
    run_last = neighbour;
  }
  above_label = default_label;
  below_label = default_label;
  lib_strcpy(comment_text, str_default);
  has_below = run_first.index00 != low.index00;
  if ( run_last.index00 == high.index00 )
    above_kind = 0;
  else
    above_kind = 2;
  run_first_value = chunk_entry_first((int)&run_first);
  if ( run_first_value >> shift == low_bound && (run_last_value = chunk_entry_first((int)&run_last), run_last_value >> shift == high_bound) )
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
    case_entry = chunk_entry_second((int)&run_first);
    return emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
  }
  else
  {
    compare_node = (int)backend_copy_expression_node(selector);
    copy_words8(&selector_type, (unsigned int *)compare_node);
    compare_value_word = chunk_entry_first((int)&run_first);
    compare_constant = make_typed_constant(compare_value_word >> shift, &selector_type);
    compare_node = (int)make_node(EXPR_LESS, compare_node, (unsigned int)compare_constant, int_type_header);
    below_low_bound = low_bound;
    run_first_for_below = chunk_entry_first((int)&run_first);
    below_high_bound = run_first_for_below >> shift;
    if ( run_first_for_below >> shift )
      --below_high_bound;
    if ( below_high_bound <= below_low_bound )
      below_high_bound = below_low_bound;
    run_last_for_above = chunk_entry_first((int)&run_last);
    above_low_bound = run_last_for_above >> shift;
    if ( run_last_for_above >> shift != -1 )
      ++above_low_bound;
    above_high_bound = high_bound;
    if ( high_bound <= above_low_bound )
      above_low_bound = above_high_bound;
    if ( run_last.index00 == run_first.index00 )
    {
      single_comment_hex = chunk_entry_first((int)&run_first);
      single_comment_value = chunk_entry_first((int)&run_first);
      lib_sprintf(comment_text, str_case_0x, single_comment_value, single_comment_hex);
      switch ( above_kind + has_below )
      {
        case 0:
          *(unsigned char *)(compare_node + 10) = 87;
          emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
          case_entry = chunk_entry_second((int)&run_first);
          result = emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
          break;
        case 1:
          if ( above_high_bound == above_low_bound && (single_check_value_high = chunk_entry_first((int)&run_first), single_check_value_high >> shift == above_low_bound) )
          {
            *(unsigned char *)(compare_node + 10) = 86;
            case_entry = chunk_entry_second((int)&run_first);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else
          {
            *(unsigned char *)(compare_node + 10) = 89;
            emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
            case_entry = chunk_entry_second((int)&run_first);
            case_label_high = *(unsigned int *)(case_entry + 12);
            chunk_entry_first((int)&run_first);
            type_class_high = backend_type_class(&selector_type);
            branch_code_high = backend_lower_condition_selector(86, type_class_high, &auxiliary_output);
            emit_jump_to_label(branch_code_high, case_label_high, comment_text);
          }
          below_shift_one = shift;
          below_high_bound_one = below_high_bound;
          below_low_bound_one = below_low_bound;
          below_default_one = default_label;
          below_high_one = *(ccm_iterator16 *)previous_chunk_iterator((unsigned int *)below_buffer_one, &run_first);
          result = emit_binary_tree(switch_info, selector, low, below_high_one, below_default_one, below_low_bound_one, below_high_bound_one, below_shift_one);
          break;
        case 2:
          if ( below_high_bound == below_low_bound && (single_check_value_low = chunk_entry_first((int)&run_first), single_check_value_low >> shift == below_low_bound) )
          {
            *(unsigned char *)(compare_node + 10) = 86;
            case_entry = chunk_entry_second((int)&run_first);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else
          {
            emit_conditional_branch((SdsTypeHeader *)compare_node, default_label, str_default);
            case_entry = chunk_entry_second((int)&run_first);
            case_label_low = *(unsigned int *)(case_entry + 12);
            chunk_entry_first((int)&run_first);
            type_class_low = backend_type_class(&selector_type);
            branch_code_low = backend_lower_condition_selector(86, type_class_low, &auxiliary_output);
            emit_jump_to_label(branch_code_low, case_label_low, comment_text);
          }
          above_shift_two = shift;
          above_high_bound_two = above_high_bound;
          above_low_bound_two = above_low_bound;
          above_default_two = default_label;
          above_high_two = high;
          above_low_two = *(ccm_iterator16 *)next_chunk_iterator(above_buffer_two, &run_last);
          result = emit_binary_tree(switch_info, selector, above_low_two, above_high_two, above_default_two, above_low_bound_two, above_high_bound_two, above_shift_two);
          break;
        case 3:
          above_done = 0;
          if ( below_high_bound == below_low_bound )
          {
            low_comment_hex = chunk_entry_first((int)&low);
            low_comment_value = chunk_entry_first((int)&low);
            lib_sprintf(comment_text, str_case_0x, low_comment_value, low_comment_hex);
            case_entry = chunk_entry_second((int)&low);
            emit_conditional_branch((SdsTypeHeader *)compare_node, *(unsigned int *)(case_entry + 12), comment_text);
          }
          else if ( above_high_bound == above_low_bound )
          {
            *(unsigned char *)(compare_node + 10) = 89;
            high_comment_hex = chunk_entry_first((int)&high);
            high_comment_value = chunk_entry_first((int)&high);
            lib_sprintf(comment_text, str_case_0x, high_comment_value, high_comment_hex);
            case_entry = chunk_entry_second((int)&high);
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
          middle_comment_hex = chunk_entry_first((int)&run_first);
          middle_comment_value = chunk_entry_first((int)&run_first);
          lib_sprintf(comment_text, str_case_0x, middle_comment_value, middle_comment_hex);
          case_entry = chunk_entry_second((int)&run_first);
          case_label_middle = *(unsigned int *)(case_entry + 12);
          chunk_entry_first((int)&run_first);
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
            above_low_three = *(ccm_iterator16 *)next_chunk_iterator(above_buffer_three, &run_last);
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
            below_high_three = *(ccm_iterator16 *)previous_chunk_iterator((unsigned int *)below_buffer_three, &run_first);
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
          case_entry = chunk_entry_second((int)&low);
          below_label = *(unsigned int *)(case_entry + 12);
          low_case_comment_hex = chunk_entry_first((int)&low);
          low_case_comment_value = chunk_entry_first((int)&low);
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
      run_first_test = chunk_entry_first((int)&run_first);
      if ( run_first_test != low_bound )
        emit_conditional_branch((SdsTypeHeader *)compare_node, below_label, comment_text);
      compare_node = (int)backend_copy_expression_node(selector);
      run_last_compare_word = chunk_entry_first((int)&run_last);
      run_last_constant = make_typed_constant(run_last_compare_word >> shift, &selector_type);
      compare_node = (int)make_node(EXPR_GREATER, compare_node, (unsigned int)run_last_constant, int_type_header);
      lib_strcpy(comment_text, str_default);
      if ( above_kind )
      {
        if ( above_high_bound == above_low_bound )
        {
          case_entry = chunk_entry_second((int)&high);
          above_label = *(unsigned int *)(case_entry + 12);
          high_case_comment_hex = chunk_entry_first((int)&high);
          high_case_comment_value = chunk_entry_first((int)&high);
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
          case_entry = chunk_entry_second((int)&run_first);
          above_label = *(unsigned int *)(case_entry + 12);
          range_comment_last_hex = chunk_entry_first((int)&run_last);
          range_comment_last = chunk_entry_first((int)&run_last);
          range_comment_first_hex = chunk_entry_first((int)&run_first);
          range_comment_first = chunk_entry_first((int)&run_first);
          lib_sprintf(comment_text, str_cases_0x_to_0x, range_comment_first, range_comment_first_hex, range_comment_last, range_comment_last_hex);
          above_kind = -above_kind;
          *(unsigned char *)(compare_node + 10) = 90;
        }
      }
      result = chunk_entry_first((int)&run_last);
      if ( result != high_bound )
        result = emit_conditional_branch((SdsTypeHeader *)compare_node, above_label, comment_text);
      if ( above_kind >= 0 )
      {
        run_jump_comment_last_hex = chunk_entry_first((int)&run_last);
        run_jump_comment_last = chunk_entry_first((int)&run_last);
        run_jump_comment_first_hex = chunk_entry_first((int)&run_first);
        run_jump_comment_first = chunk_entry_first((int)&run_first);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_jump_comment_first, run_jump_comment_first_hex, run_jump_comment_last, run_jump_comment_last_hex);
        case_entry = chunk_entry_second((int)&run_first);
        result = emit_jump_to_label(branch_always_code, *(unsigned int *)(case_entry + 12), comment_text);
      }
      if ( has_below )
      {
        put_internal_label_line(below_label);
        below_shift_run = shift;
        below_high_bound_run = below_high_bound;
        below_low_bound_run = below_low_bound;
        below_default_run = default_label;
        below_high_run = *(ccm_iterator16 *)previous_chunk_iterator((unsigned int *)below_buffer_run, &run_first);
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
        above_low_run = *(ccm_iterator16 *)next_chunk_iterator(above_buffer_run, &run_last);
        return emit_binary_tree(switch_info, selector, above_low_run, above_high_run, above_default_run, above_low_bound_run, above_high_bound_run, above_shift_run);
      }
    }
  }
  return result;
}
