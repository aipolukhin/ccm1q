/* 00476ee4 emit_binary_tree (READ: switch_binary's recursive compare tree over the cases between two iterators (by value, ccm_iterator16): from the middle case the run of consecutive values with one label widened both ways; the run covering the bounds a jump to its label; else a compare (0x58) of the selector with the run's first value and conditional branches (0x56 equal, 0x57/0x59/0x5a by the run's place), the sides below and above emitted by recursion with internal labels (ccm_new_internal_name_id, put_internal_label_line) and case comments. Restored in Phase 3.) */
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
extern unsigned int *__cdecl make_chunk_iterator(unsigned int *, unsigned int, unsigned int) __asm__("FUN_0047a241");
extern unsigned int *__cdecl previous_chunk_iterator(unsigned int *, _DWORD *) __asm__("FUN_0047a160");
extern int __cdecl chunk_entry_first(int) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second(int) __asm__("FUN_0047a221");
extern _DWORD *__cdecl next_chunk_iterator(_DWORD *, _DWORD *) __asm__("FUN_0047a0e0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_default[] __asm__("s_;_default_004ae2d8");
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_case_0x[] __asm__("s_;_case_%lu(0x%lX)_004ae2e8");
extern int __cdecl emit_jump_to_label(int, unsigned int, char *Source) __asm__("FUN_00450010");
extern int branch_always_code __asm__("DAT_004bc814");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int, _DWORD *) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern int __cdecl emit_conditional_branch(SdsTypeHeaderCandidate *, unsigned int, char *Source) __asm__("FUN_0045008c");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl backend_lower_condition_selector(int condition_code, signed __int8 type_class, int *auxiliary_output) __asm__("FUN_00470323");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern char str_0x_0x[] __asm__("s_;_0x%lX_<==>_0x%lX_004ae1b0");
extern int __cdecl put_internal_label_line(unsigned int) __asm__("FUN_00454cc9");
extern char str_cases_0x_to_0x[] __asm__("s_;_cases_%lu(0x%lX)_to_%lu(0x%lX)_004ae300");
int __cdecl emit_binary_tree(unsigned int switch_info, const void *selector, ccm_iterator16 low, ccm_iterator16 high, int default_label, unsigned int low_bound, unsigned int high_bound, int shift) __asm__("FUN_00476ee4");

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
  int cursor_value; // ebx
  int previous_value; // eax
  int next_value; // ebx
  int run_end_value; // eax
  unsigned int run_first_value; // eax
  unsigned int run_last_value; // eax
  int result; // eax
  unsigned int compare_value_word; // eax
  SdsNodeCandidate *compare_constant; // eax
  unsigned int run_first_for_below; // eax
  unsigned int run_last_for_above; // eax
  int low_case_comment_value; // eax
  int run_first_test; // eax
  unsigned int run_last_compare_word; // eax
  SdsNodeCandidate *run_last_constant; // eax
  int high_case_comment_value; // eax
  int range_comment_first; // eax
  int run_jump_comment_first; // eax
  int single_comment_value; // eax
  unsigned int single_check_value_high; // eax
  signed __int8 type_class_high; // al
  int branch_code_high; // eax
  unsigned int single_check_value_low; // eax
  signed __int8 type_class_low; // al
  int branch_code_low; // eax
  int high_comment_value; // eax
  int low_comment_value; // eax
  int middle_comment_value; // eax
  signed __int8 type_class_middle; // al
  int branch_code_middle; // eax
  int below_default_run; // [esp-10h] [ebp-190h]
  int above_default_run; // [esp-10h] [ebp-190h]
  int below_default_one; // [esp-10h] [ebp-190h]
  int above_default_two; // [esp-10h] [ebp-190h]
  int above_default_three; // [esp-10h] [ebp-190h]
  int below_default_three; // [esp-10h] [ebp-190h]
  int range_comment_first_hex; // [esp-Ch] [ebp-18Ch]
  int run_jump_comment_first_hex; // [esp-Ch] [ebp-18Ch]
  unsigned int below_low_bound_run; // [esp-Ch] [ebp-18Ch]
  unsigned int above_low_bound_run; // [esp-Ch] [ebp-18Ch]
  unsigned int below_low_bound_one; // [esp-Ch] [ebp-18Ch]
  unsigned int above_low_bound_two; // [esp-Ch] [ebp-18Ch]
  unsigned int above_low_bound_three; // [esp-Ch] [ebp-18Ch]
  unsigned int below_low_bound_three; // [esp-Ch] [ebp-18Ch]
  int range_comment_last; // [esp-8h] [ebp-188h]
  int run_jump_comment_last; // [esp-8h] [ebp-188h]
  unsigned int below_high_bound_run; // [esp-8h] [ebp-188h]
  unsigned int above_high_bound_run; // [esp-8h] [ebp-188h]
  unsigned int case_label_high; // [esp-8h] [ebp-188h]
  unsigned int below_high_bound_one; // [esp-8h] [ebp-188h]
  unsigned int case_label_low; // [esp-8h] [ebp-188h]
  unsigned int above_high_bound_two; // [esp-8h] [ebp-188h]
  unsigned int case_label_middle; // [esp-8h] [ebp-188h]
  unsigned int above_high_bound_three; // [esp-8h] [ebp-188h]
  unsigned int below_high_bound_three; // [esp-8h] [ebp-188h]
  int low_case_comment_hex; // [esp-4h] [ebp-184h]
  int high_case_comment_hex; // [esp-4h] [ebp-184h]
  int range_comment_last_hex; // [esp-4h] [ebp-184h]
  int run_jump_comment_last_hex; // [esp-4h] [ebp-184h]
  int below_shift_run; // [esp-4h] [ebp-184h]
  int above_shift_run; // [esp-4h] [ebp-184h]
  int single_comment_hex; // [esp-4h] [ebp-184h]
  int below_shift_one; // [esp-4h] [ebp-184h]
  int above_shift_two; // [esp-4h] [ebp-184h]
  int high_comment_hex; // [esp-4h] [ebp-184h]
  int low_comment_hex; // [esp-4h] [ebp-184h]
  int middle_comment_hex; // [esp-4h] [ebp-184h]
  int above_shift_three; // [esp-4h] [ebp-184h]
  int below_shift_three; // [esp-4h] [ebp-184h]
  char below_buffer_three[16]; // [esp+10h] [ebp-170h] BYREF
  int above_buffer_three[4]; // [esp+20h] [ebp-160h] BYREF
  unsigned int split_low_text; // [esp+30h] [ebp-150h]
  unsigned int split_high_text; // [esp+34h] [ebp-14Ch]
  int above_buffer_two[4]; // [esp+38h] [ebp-148h] BYREF
  char below_buffer_one[16]; // [esp+48h] [ebp-138h] BYREF
  int above_buffer_run[4]; // [esp+58h] [ebp-128h] BYREF
  char below_buffer_run[16]; // [esp+68h] [ebp-118h] BYREF
  unsigned int above_range_low_text; // [esp+78h] [ebp-108h]
  unsigned int above_range_high_text; // [esp+7Ch] [ebp-104h]
  unsigned int below_range_low_text; // [esp+80h] [ebp-100h]
  unsigned int below_range_high_text; // [esp+84h] [ebp-FCh]
  unsigned int bounds_low_text; // [esp+88h] [ebp-F8h]
  unsigned int bounds_high_text; // [esp+8Ch] [ebp-F4h]
  BOOL next_same_label; // [esp+90h] [ebp-F0h]
  BOOL next_consecutive; // [esp+94h] [ebp-ECh]
  _DWORD next_buffer[6]; // [esp+98h] [ebp-E8h] BYREF
  char previous_buffer[16]; // [esp+B0h] [ebp-D0h] BYREF
  unsigned int middle_buffer[4]; // [esp+C0h] [ebp-C0h] BYREF
  char comment_text[68]; // [esp+D0h] [ebp-B0h] BYREF
  BOOL has_below; // [esp+114h] [ebp-6Ch]
  int above_kind; // [esp+118h] [ebp-68h]
  unsigned int below_low_bound; // [esp+11Ch] [ebp-64h]
  unsigned int above_high_bound; // [esp+120h] [ebp-60h]
  ccm_iterator16 neighbour; // [esp+124h] [ebp-5Ch] BYREF
  int auxiliary_output; // [esp+134h] [ebp-4Ch] BYREF
  SdsTypeHeaderCandidate selector_type; // [esp+138h] [ebp-48h] BYREF
  ccm_iterator16 run_last; // [esp+140h] [ebp-40h] BYREF
  int above_done; // [esp+150h] [ebp-30h]
  ccm_iterator16 run_first; // [esp+154h] [ebp-2Ch] BYREF
  unsigned int above_low_bound; // [esp+164h] [ebp-1Ch]
  unsigned int below_high_bound; // [esp+168h] [ebp-18h]
  int below_label; // [esp+16Ch] [ebp-14h]
  int above_label; // [esp+170h] [ebp-10h]
  int compare_node; // [esp+174h] [ebp-Ch]
  int neighbour_label; // [esp+178h] [ebp-8h]
  int case_entry; // [esp+17Ch] [ebp-4h]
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
    return emit_jump_to_label(branch_always_code, *(_DWORD *)(case_entry + 12), comment_text);
  }
  else
  {
    compare_node = (int)backend_copy_expression_node(selector);
    copy_words8(&selector_type, (_DWORD *)compare_node);
    compare_value_word = chunk_entry_first((int)&run_first);
    compare_constant = make_typed_constant(compare_value_word >> shift, &selector_type);
    compare_node = (int)make_node(0x58u, compare_node, (unsigned int)compare_constant, int_type_header);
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
          *(_BYTE *)(compare_node + 10) = 87;
          emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, default_label, str_default);
          case_entry = chunk_entry_second((int)&run_first);
          result = emit_jump_to_label(branch_always_code, *(_DWORD *)(case_entry + 12), comment_text);
          break;
        case 1:
          if ( above_high_bound == above_low_bound && (single_check_value_high = chunk_entry_first((int)&run_first), single_check_value_high >> shift == above_low_bound) )
          {
            *(_BYTE *)(compare_node + 10) = 86;
            case_entry = chunk_entry_second((int)&run_first);
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, *(_DWORD *)(case_entry + 12), comment_text);
          }
          else
          {
            *(_BYTE *)(compare_node + 10) = 89;
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, default_label, str_default);
            case_entry = chunk_entry_second((int)&run_first);
            case_label_high = *(_DWORD *)(case_entry + 12);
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
            *(_BYTE *)(compare_node + 10) = 86;
            case_entry = chunk_entry_second((int)&run_first);
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, *(_DWORD *)(case_entry + 12), comment_text);
          }
          else
          {
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, default_label, str_default);
            case_entry = chunk_entry_second((int)&run_first);
            case_label_low = *(_DWORD *)(case_entry + 12);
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
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, *(_DWORD *)(case_entry + 12), comment_text);
          }
          else if ( above_high_bound == above_low_bound )
          {
            *(_BYTE *)(compare_node + 10) = 89;
            high_comment_hex = chunk_entry_first((int)&high);
            high_comment_value = chunk_entry_first((int)&high);
            lib_sprintf(comment_text, str_case_0x, high_comment_value, high_comment_hex);
            case_entry = chunk_entry_second((int)&high);
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, *(_DWORD *)(case_entry + 12), comment_text);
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
            emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, below_label, comment_text);
          }
          middle_comment_hex = chunk_entry_first((int)&run_first);
          middle_comment_value = chunk_entry_first((int)&run_first);
          lib_sprintf(comment_text, str_case_0x, middle_comment_value, middle_comment_hex);
          case_entry = chunk_entry_second((int)&run_first);
          case_label_middle = *(_DWORD *)(case_entry + 12);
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
          below_label = *(_DWORD *)(case_entry + 12);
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
        emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, below_label, comment_text);
      compare_node = (int)backend_copy_expression_node(selector);
      run_last_compare_word = chunk_entry_first((int)&run_last);
      run_last_constant = make_typed_constant(run_last_compare_word >> shift, &selector_type);
      compare_node = (int)make_node(0x59u, compare_node, (unsigned int)run_last_constant, int_type_header);
      lib_strcpy(comment_text, str_default);
      if ( above_kind )
      {
        if ( above_high_bound == above_low_bound )
        {
          case_entry = chunk_entry_second((int)&high);
          above_label = *(_DWORD *)(case_entry + 12);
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
          above_label = *(_DWORD *)(case_entry + 12);
          range_comment_last_hex = chunk_entry_first((int)&run_last);
          range_comment_last = chunk_entry_first((int)&run_last);
          range_comment_first_hex = chunk_entry_first((int)&run_first);
          range_comment_first = chunk_entry_first((int)&run_first);
          lib_sprintf(comment_text, str_cases_0x_to_0x, range_comment_first, range_comment_first_hex, range_comment_last, range_comment_last_hex);
          above_kind = -above_kind;
          *(_BYTE *)(compare_node + 10) = 90;
        }
      }
      result = chunk_entry_first((int)&run_last);
      if ( result != high_bound )
        result = emit_conditional_branch((SdsTypeHeaderCandidate *)compare_node, above_label, comment_text);
      if ( above_kind >= 0 )
      {
        run_jump_comment_last_hex = chunk_entry_first((int)&run_last);
        run_jump_comment_last = chunk_entry_first((int)&run_last);
        run_jump_comment_first_hex = chunk_entry_first((int)&run_first);
        run_jump_comment_first = chunk_entry_first((int)&run_first);
        lib_sprintf(comment_text, str_cases_0x_to_0x, run_jump_comment_first, run_jump_comment_first_hex, run_jump_comment_last, run_jump_comment_last_hex);
        case_entry = chunk_entry_second((int)&run_first);
        result = emit_jump_to_label(branch_always_code, *(_DWORD *)(case_entry + 12), comment_text);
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
