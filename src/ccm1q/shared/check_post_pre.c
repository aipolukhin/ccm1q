#include "compiler_abi.h"
#include "options_file.h"
#include "address_increments.h"
#include "compiler_operators.h"
extern int lib_printf(const char *const Format, ...);
extern char str_check_post_pre_begin[];
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern unsigned int long_type_header[2];
extern char str_match_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char address_update_after_trace_end[];
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern char str_no_match_en[];
extern char address_update_before_trace_end[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *node);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int flags);
extern SdsInstructionRule *ccm1q_ref_operand_decrement_in_place_or_increment_in_place_rules;
extern char str_check_post_pre_done[];
int check_post_pre();

int check_post_pre()
{
  int result;
  SdsExpression *read_copy;
  SdsExpression *step_back_constant;
  SdsExpression *stepped_back;
  SdsExpression *step_constant;
  ccm1q_expression_view swap_buffer;
  ccm1q_expression_view *increment_view;
  ccm1q_expression_view *read_view;
  SdsTypeHeader target_type;
  SdsExpression *step_node;
  ccm1q_expression_view *read_node;
  SdsExpression *node;
  SdsPendingAddressIncrement *pending_increment;

  result = compiler_options.optimize_expressions;
  if ( compiler_options.optimize_expressions )
  {
    if ( compiler_options.dump_function_passes )
      lib_printf(str_check_post_pre_begin);
    for ( pending_increment = reset_counter_once(0); pending_increment; pending_increment = pending_increment->next )
    {
      read_node = (ccm1q_expression_view *)pending_increment->indirection->value_or_left;
      node = backend_copy_expression_node(read_node);
      if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
        node->opcode = EXPR_DECREMENT_IN_PLACE;
      else
        node->opcode = EXPR_INCREMENT_IN_PLACE;
      node->value_or_left = (unsigned int)read_node;
      step_node = make_typed_constant(pending_increment->step, long_type_header);
      node->high_word_or_right = (unsigned int)step_node;
      if ( backend_match_operand_rule_list(&ccm1q_ref_operand_decrement_in_place_or_increment_in_place_rules, node, 0, -1, 0) )
      {
        if ( compiler_options.dump_function_passes )
        {
          lib_printf(str_match_en);
          print_hex_word(&debug_output_file, (int)pending_increment->indirection);
          lib_printf(address_update_after_trace_end);
        }
        increment_view = (ccm1q_expression_view *)node;
        read_view = read_node;
        node->value_or_left = (unsigned int)node;
        copy_words48(&swap_buffer, increment_view);
        copy_words48(increment_view, read_view);
        copy_words48(read_view, &swap_buffer);
        pending_increment->flags |= SDS_INCREMENT_MATCHED;
      }
      else
      {
        if ( compiler_options.dump_function_passes )
        {
          lib_printf(str_no_match_en);
          print_hex_word(&debug_output_file, (int)pending_increment->indirection);
          lib_printf(address_update_before_trace_end);
        }
        pending_increment->indirection->flags &= 0xFFCFu;
        step_constant = make_int_constant(pending_increment->step <= 0 ? -1 : 1);
        read_copy = backend_copy_expression_node(read_node);
        node = make_assignment(EXPR_ADD_ASSIGN, read_copy, step_constant);
        if ( (pending_increment->flags & SDS_INCREMENT_BACKWARD) != 0 )
        {
          copy_words8(&target_type, node);
          step_back_constant = make_int_constant(pending_increment->step <= 0 ? 1 : -1);
          stepped_back = make_addition_expression(node, step_back_constant);
          node = backend_convert_expression_type(stepped_back, &target_type);
        }
        copy_words48(read_node, (const ccm1q_expression_view *)node);
        pending_increment->flags |= SDS_INCREMENT_EXPANDED;
      }
    }
    result = compiler_options.dump_function_passes;
    if ( compiler_options.dump_function_passes )
      return lib_printf(str_check_post_pre_done);
  }
  return result;
}
