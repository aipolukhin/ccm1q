/* Match instruction rules for the entire expression and materialize deferred operands. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "driver_streams.h"
#include "type_queries.h"
#include "record_copy.h"
#include "template_output.h"
#include "register_reuse.h"
#include "m68k_selection.h"
#include "compiler_operators.h"
#include "options_file.h"
#include "instruction_rules.h"
#include "expression_listing.h"

int lib_printf(const char *const Format, ...);
extern char str_inst_aplist_0x_en[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_wantpl_0x_flags_0x[];
int dump_expression_node(int);
extern SdsTypeHeader *codegen_expression_root;
extern char str_inst_0[];
extern short register_type_class_masks[];
int backend_type_class(SdsTypeHeader *type);
int backend_query_type_selector(SdsTypeHeader *type);
extern unsigned int register_masks[24];
extern int registers_taken;
extern int backend_context_register_mask;
extern unsigned int ccm_internal_stack_adjustment;
int simple_address_operand(SdsExpression *node);
extern SdsInstructionRule *pea_push_rule_list;
char *lib_strchr(const char *Str, int type_selector);
char *backend_save_operand_text(char *Source);
void backend_release_operand_text(int);
int backend_count_required_temporaries(int selector, unsigned int excluded_mask);
extern char str_inst_using_plate_0x_rbusy_0x[];
extern unsigned int ccm_busy_register_mask;
extern SdsTypeHeader left_operand_type;
extern SdsTypeHeader right_operand_type;
int save_registers(int);
int lib_flsbuf(int Ch, FILE *File);
int rputs(const char *, FILE *File);
int restore_registers(int);
int check_output_stream(int);
void backend_invalidate_register_mask(unsigned int invalidated_mask);
int invalidate_reuse_through(int);
int invalidate_memory_class(int write_type_class);
void ccm_release_tree_registers(int);
extern char str_return_from_inst_en_0x[];
extern char str_paren_colon_newline[];
SdsReuseEntry *invalidate_flagged_expressions(unsigned short);
extern char str_inst_data[];
int report_message_0x29(char *Source);
extern char str_coding[];
extern FILE error_output_file;
extern char str_inst_no_match_and_not_crunched[];
SdsInstructionRule *select_push_operand_rule(void);
extern char str_inst_notcrunched[];
extern char str_inst_no_match_or_almost_match_f[];
int split_compound_assignment(SdsExpression *);
extern char str_inst_last_gasp_try_moving_to_me[];
void backend_materialize_expression(SdsExpression *node, int mode);
int is_direct_operand_opcode(int);
int load(SdsInstructionRule *rule, SdsExpression *node, int);
void invalidate_dependency_mask(unsigned int invalidated_mask);
SdsExpression *prepend_register_store(SdsExpression *node, SdsExpression *destination, unsigned int register_id);

static void swap_operand_matches(SdsMatchResult *first, short *first_affinity,
                                 SdsMatchResult *second, short *second_affinity)
{
  short affinity = *first_affinity;

  *first_affinity = *second_affinity;
  *second_affinity = affinity;
  matched_operand = *first;
  *first = *second;
  *second = matched_operand;
}

struct InstructionChoice {
  SdsInstructionRule *rule;
  int temporary_count;
  SdsMatchResult left;
  SdsMatchResult right;
  SdsMatchResult auxiliary;
};

static void replace_expression_value(SdsExpression *node, const SdsExpression *value)
{
  SdsTypeHeader type = node->type_header;

  copy_expression_record(node, value);
  node->type_header = type;
}

static void trace_instruction_result(SdsExpression *node)
{
  backend_context_register_mask = 0;
  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_return_from_inst_en_0x);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_paren_colon_newline);
    dump_expression_node((int)codegen_expression_root);
  }
}

static _Noreturn void fail_instruction_selection(SdsExpression *node)
{
  report_message_0x29(str_coding);
  side_expression(node, 0, &error_output_file);
  report_internal_error(str_coding);
}

static int emit_matched_rule(SdsExpression *node, SdsInstructionRule *candidate_rule,
                             int opcode, unsigned int flags,
                             SdsExpression *left_node, SdsExpression *right_node,
                             const SdsMatchResult *left_match, const SdsMatchResult *right_match)
{
  unsigned int request_value_flag = flags & M68K_SELECT_TEST_VALUE;
  unsigned int assignment_return_flag = flags & M68K_SELECT_KEEP_ASSIGNMENT;
  unsigned int preserved_register_mask;
  int destination_type_class;
  int right_opcode_for_assignment;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inst_using_plate_0x_rbusy_0x, candidate_rule, ccm_busy_register_mask);
  left_operand_type = left_match->matched_type;
  right_operand_type = right_match->matched_type;
  close_call_spills(node);
  preserved_register_mask = backend_expand_rule_template(
                                                 candidate_rule,
                                                 node,
                                                 right_match->register_mask | left_match->register_mask | matched_auxiliary_operand.register_mask,
                                                 left_match->expansion,
                                                 right_match->expansion);
  if ( preserved_register_mask )
  {
    save_registers(preserved_register_mask);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  rputs(asm_template_buffer, asm_output);
  if ( preserved_register_mask )
  {
    restore_registers(preserved_register_mask);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  check_output_stream((int)asm_output);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
  {
    if ( left_node->opcode == EXPR_REGISTER )
    {
      if ( opcode == EXPR_ASSIGN )
        ccm_bind_special_temporary((int)left_node->register_id, right_node);
      else
        backend_invalidate_register_mask(register_masks[left_node->register_id]);
    }
    else
    {
      if ( left_node->opcode == EXPR_INDIRECTION && (left_node->flags & 3) != 0 )
      {
        invalidate_reuse_through((int)left_node);
      }
      else if ( (left_node->flags & 4) != 0 )
      {
        invalidate_memory_class((int)left_node->saved_type_class);
      }
      else
      {
        destination_type_class = backend_type_class(&left_node->type_header);
        invalidate_memory_class(destination_type_class);
      }
      if ( opcode == EXPR_ASSIGN && right_node->opcode == EXPR_REGISTER )
        trkadd(right_node->register_id, left_node);
    }
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
  {
    backend_release_operand_text((int)right_match->expansion);
    if ( opcode == EXPR_ASSIGN && !assignment_return_flag && (!request_value_flag || !candidate_rule->opcode_dependent_aux) )
    {
      right_opcode_for_assignment = (char)right_node->opcode;
      if ( right_opcode_for_assignment == EXPR_REGISTER || right_opcode_for_assignment == EXPR_CONSTANT )
      {
        if ( !header_is_bit_field(left_node)
          && left_node->opcode != EXPR_REGISTER
          && (left_node->opcode != EXPR_INDIRECTION || (left_node->flags & 1) == 0) )
        {

          backend_release_operand_text((int)left_match->expansion);
          ccm_release_tree_registers((int)left_node);
          replace_expression_value(node, right_node);
          trace_instruction_result(node);
          return 1;
        }
      }
    }
    ccm_release_tree_registers((int)right_node);
  }
  backend_release_operand_text((int)left_match->expansion);
  if ( opcode == EXPR_PUSH_ARGUMENT )
  {
    if ( ccm_internal_stack_adjustment )
    {
      backend_invalidate_register_mask(ccm_internal_stack_adjustment);
      invalidate_flagged_expressions(8u);
    }
    ccm_release_tree_registers((int)left_node);
    node->opcode = EXPR_NO_VALUE;
  }
  else if ( opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER )
  {
    ccm_release_tree_registers((int)left_node);
    node->opcode = EXPR_CONDITION_CODES;
    node->condition_code = 0;
  }
  else if ( opcode == EXPR_TEST_VALUE || opcode == EXPR_TEST_BIT || request_value_flag && candidate_rule->opcode_dependent_aux )
  {
    ccm_release_tree_registers((int)left_node);
    node->opcode = EXPR_CONDITION_CODES;
    node->condition_code = candidate_rule->opcode_dependent_aux;
    if ( !node->condition_code )
      report_internal_error(str_inst_data);
  }
  else
  {
    strip_operators(left_node);
    replace_expression_value(node, left_node);
  }
  trace_instruction_result(node);
  return 0;
}

static bool prepare_unmatched_operands(SdsExpression *node, int opcode)
{
  SdsExpression *rewritten_operand;
  SdsInstructionRule *push_operand_rule;
  SdsExpression *destination_operand;
  int operand_opcode;

  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inst_no_match_and_not_crunched);
  if ( opcode == EXPR_PUSH_ARGUMENT )
  {
    rewritten_operand = node->left_operand;
    operand_opcode = (char)rewritten_operand->opcode;
    if ( (backend_opcode_class_flags[operand_opcode] & EXPR_CLASS_LEAF) == 0 && operand_opcode != EXPR_INDIRECTION )
    {
      if ( ccm_internal_stack_adjustment && simple_address_operand(rewritten_operand) )
      {
        push_operand_rule = select_push_operand_rule();
        select_expression(rewritten_operand, push_operand_rule, 0, 0, EXPR_PUSH_ARGUMENT, 0);
      }
      else
      {
        select_expression(rewritten_operand, 0, 0, 0, EXPR_PUSH_ARGUMENT, 0);
      }
      return 1;
    }
  }
  else if ( opcode == EXPR_ASSIGN )
  {
    rewritten_operand = node->right_operand;
    operand_opcode = (char)rewritten_operand->opcode;
    if ( (backend_opcode_class_flags[operand_opcode] & EXPR_CLASS_LEAF) == 0 && operand_opcode != EXPR_INDIRECTION )
    {
      destination_operand = node->left_operand;
      select_expression(rewritten_operand, 0, 0, 0, EXPR_ASSIGN, &destination_operand);
      select_expression(
        node->left_operand,
        0,
        16,
        0,
        51,
        0);
      return 1;
    }
  }
  else
  {
    report_internal_error(str_inst_notcrunched);
  }
  return 0;
}

static int retry_with_materialized_operands(SdsInstructionRule **rule_list,
                                             SdsExpression *node, SdsInstructionRule *wanted_rule,
                                             SdsExpression *left_node, SdsExpression *right_node,
                                             int opcode, unsigned int remaining_flags)
{
  unsigned int request_value_flag = remaining_flags & M68K_SELECT_TEST_VALUE;
  unsigned int assignment_return_flag = remaining_flags & M68K_SELECT_KEEP_ASSIGNMENT;
  unsigned int consider_auxiliary_operand = remaining_flags & M68K_SELECT_AUXILIARY_OPERAND;
  SdsExpression *rewritten_operand;
  SdsExpression *saved_destination;
  int operand_opcode;
  int materialized_operand;

  materialized_operand = 0;
  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inst_no_match_or_almost_match_f);
  if ( opcode == EXPR_TEST_BIT )
  {
    node->opcode = EXPR_BITWISE_AND;
    select_expression(node, 0, request_value_flag | M68K_SELECT_DIRECT_TEST, 0, 0, 0);
    return 0;
  }
  if ( split_compound_assignment(node) )
    return 0;
  if ( test_bit_field(node, request_value_flag) )
    return 0;
  if ( assign_bit_field(node) )
    return 0;
  if ( compiler_options.trace_instruction_selection )
    lib_printf(str_inst_last_gasp_try_moving_to_me);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
  {
    if ( consider_auxiliary_operand )
    {
      operand_opcode = (char)right_node->opcode;
      if ( (backend_opcode_class_flags[operand_opcode] & EXPR_CLASS_BINARY) != 0 )
      {
        operand_opcode = (signed char)right_node->right_operand->opcode;
        if ( is_direct_operand_opcode(operand_opcode) )
        {
          backend_materialize_expression(right_node->right_operand, 0);
          materialized_operand = 1;
        }
      }
      operand_opcode = (signed char)right_node->left_operand->opcode;
      if ( !materialized_operand && is_direct_operand_opcode(operand_opcode) )
      {
        backend_materialize_expression(right_node->left_operand, 0);
        materialized_operand = 1;
      }
    }
    else
    {
      operand_opcode = (char)right_node->opcode;
      if ( is_direct_operand_opcode(operand_opcode) )
      {
        backend_materialize_expression(right_node, 0);
        materialized_operand = 1;
      }
    }
  }
  operand_opcode = (char)left_node->opcode;
  if ( !materialized_operand && is_direct_operand_opcode(operand_opcode) )
  {
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && operand_opcode == EXPR_REGISTER && left_node->register_id != (unsigned int)-1 )
    {
      saved_destination = backend_clone_expression_form(left_node, 0);
      if ( left_node->opcode == EXPR_REGISTER )
        backend_materialize_expression(left_node, 0);
      SdsTypeHeader result_type = node->type_header;
      rewritten_operand = make_binary_node(opcode, left_node, right_node, &result_type);
      node->opcode = EXPR_ASSIGN;
      node->left_operand = saved_destination;
      node->right_operand = rewritten_operand;
      emit_instruction(rule_list, rewritten_operand, 0, remaining_flags & ~M68K_SELECT_TEST_VALUE);
      select_expression(node, wanted_rule, assignment_return_flag, 0, 0, 0);
      return 0;
    }
    backend_materialize_expression(left_node, 0);
    materialized_operand = 1;
  }
  if ( materialized_operand )
  {
    emit_instruction(rule_list, node, wanted_rule, remaining_flags);
    return 0;
  }
  fail_instruction_selection(node);
}

static int emit_deferred_rule(SdsExpression *node, SdsInstructionRule *wanted_rule,
                              SdsExpression *left_node, int opcode, struct InstructionChoice *choice,
                              unsigned int remaining_flags)
{
  unsigned int assignment_return_flag = remaining_flags & M68K_SELECT_KEEP_ASSIGNMENT;
  unsigned int consider_auxiliary_operand = remaining_flags & M68K_SELECT_AUXILIARY_OPERAND;
  short left_affinity;
  short right_affinity;
  int auxiliary_affinity;
  SdsExpression *saved_right_node;
  unsigned char right_register;
  SdsExpression *saved_left_node;
  SdsExpression *saved_auxiliary_node;
  unsigned char auxiliary_register;
  unsigned char left_register;
  SdsExpression *saved_destination_operand;
  unsigned int loaded_register_mask;
  SdsInstructionRule *single_rule_list[2];
  int node_replaced;
  SdsExpression *rewritten_operand;
  bool replace_assignment_with_register = 0;

  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
    && !choice->left.expansion
    && choice->left.deferred_node == left_node
    && !ccm_is_temporary_register_node(left_node) )
  {
    choice->left.score.destructive = 1;
    replace_assignment_with_register = 1;
  }
  if ( !choice->left.expansion && choice->left.deferred_rule->node_opcode == EXPR_NO_VALUE && (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    saved_destination_operand = backend_clone_expression_form(node->left_operand, 0);
  else
    saved_destination_operand = 0;
  matched_auxiliary_operand.score.affinity = 0;
  right_affinity = 0;
  left_affinity = 0;
  if ( !choice->left.expansion )
  {
    if ( choice->left.deferred_rule->node_opcode == EXPR_NO_VALUE )
      left_affinity = choice->left.deferred_rule->opcode_dependent_aux + 1;
    else
      left_affinity = -1;
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && !choice->right.expansion )
  {
    right_affinity = choice->right.deferred_rule->node_opcode == EXPR_NO_VALUE ? choice->right.deferred_rule->opcode_dependent_aux + 1 : -1;
    if ( consider_auxiliary_operand && choice->auxiliary.deferred_node )
    {
      if ( choice->auxiliary.deferred_rule->node_opcode == EXPR_NO_VALUE )
        matched_auxiliary_operand.score.affinity = choice->auxiliary.deferred_rule->opcode_dependent_aux + 1;
      else
        matched_auxiliary_operand.score.affinity = -1;
    }
  }
  saved_auxiliary_node = 0;
  saved_right_node = 0;
  saved_left_node = 0;
  loaded_register_mask = 0;
  if ( left_affinity )
  {
    if ( choice->left.score.destructive )
    {
      saved_left_node = backend_clone_expression_form(choice->left.deferred_node, 0);
      left_register = choice->left.deferred_rule->opcode_dependent_aux;
      loaded_register_mask = register_masks[left_register];
      if ( replace_assignment_with_register )
      {
        if ( opcode == EXPR_ASSIGN )
        {
          ccm_release_tree_registers((int)choice->left.deferred_node);
          choice->left.deferred_node->opcode = EXPR_REGISTER;
          choice->left.deferred_node->register_id = (unsigned int)-1;
        }
      }
    }
  }
  if ( right_affinity && choice->right.score.destructive )
  {
    saved_right_node = backend_clone_expression_form(choice->right.deferred_node, 0);
    right_register = choice->right.deferred_rule->opcode_dependent_aux;
    loaded_register_mask |= register_masks[right_register];
  }
  if ( matched_auxiliary_operand.score.affinity && choice->auxiliary.score.destructive )
  {
    saved_auxiliary_node = backend_clone_expression_form(choice->auxiliary.deferred_node, 0);
    auxiliary_register = choice->auxiliary.deferred_rule->opcode_dependent_aux;
    loaded_register_mask |= register_masks[auxiliary_register];
  }
  /* Materialize higher-affinity registers first. Use the shared match slot while swapping. */
  if ( left_affinity > 0 && right_affinity > 0 && left_affinity < right_affinity )
  {
    swap_operand_matches(&choice->left, &left_affinity,
                         &choice->right, &right_affinity);
  }
  if ( left_affinity > 0 && matched_auxiliary_operand.score.affinity > 0 && matched_auxiliary_operand.score.affinity > left_affinity )
  {
    swap_operand_matches(&choice->left, &left_affinity,
                         &choice->auxiliary, &matched_auxiliary_operand.score.affinity);
  }
  if ( right_affinity > 0 && matched_auxiliary_operand.score.affinity > 0 && matched_auxiliary_operand.score.affinity > right_affinity )
  {
    swap_operand_matches(&choice->right, &right_affinity,
                         &choice->auxiliary, &matched_auxiliary_operand.score.affinity);
  }
  if ( (opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER) && right_affinity < 0 && left_affinity < 0 )
  {
    swap_operand_matches(&choice->left, &left_affinity,
                         &choice->right, &right_affinity);
  }
  auxiliary_affinity = matched_auxiliary_operand.score.affinity;
  if ( matched_auxiliary_operand.score.affinity )
    load(choice->auxiliary.deferred_rule, choice->auxiliary.deferred_node, 0);
  if ( right_affinity )
    load(choice->right.deferred_rule, choice->right.deferred_node, 0);
  if ( left_affinity )
    load(choice->left.deferred_rule, choice->left.deferred_node, 0);
  if ( auxiliary_affinity && choice->auxiliary.deferred_rule->node_opcode == EXPR_REGISTER )
    load(choice->auxiliary.deferred_rule, choice->auxiliary.deferred_node, 0);
  if ( right_affinity && choice->right.deferred_rule->node_opcode == EXPR_REGISTER )
    load(choice->right.deferred_rule, choice->right.deferred_node, 0);
  if ( left_affinity && choice->left.deferred_rule->node_opcode == EXPR_REGISTER )
    load(choice->left.deferred_rule, choice->left.deferred_node, 0);
  ccm_busy_register_mask &= ~loaded_register_mask;
  registers_taken |= loaded_register_mask;
  single_rule_list[0] = choice->rule;
  single_rule_list[1] = 0;
  if ( loaded_register_mask )
    remaining_flags &= ~M68K_SELECT_TEST_VALUE;
  node_replaced = emit_instruction(single_rule_list, node, wanted_rule, remaining_flags | M68K_SELECT_OPERANDS_LOADED);
  if ( !node_replaced && saved_destination_operand && opcode != EXPR_PUSH_ARGUMENT && node->opcode != EXPR_CONDITION_CODES )
  {
    replace_expression_value(node, saved_destination_operand);
  }
  registers_taken &= ~loaded_register_mask;
  invalidate_dependency_mask(loaded_register_mask);
  ccm_busy_register_mask |= loaded_register_mask;
  left_node = 0;
  if ( replace_assignment_with_register )
  {
    rewritten_operand = make_register_store(saved_left_node, left_register);
    copy_expression_record(node, rewritten_operand);
  }
  else if ( saved_left_node )
  {
    rewritten_operand = find_register_node(node, left_register);
    if ( rewritten_operand )
    {
      left_node = make_register_store(saved_left_node, left_register);
      copy_expression_record(rewritten_operand, left_node);
      left_node = rewritten_operand;
    }
    else
    {
      prepend_register_store(node, saved_left_node, left_register);
    }
  }
  if ( saved_right_node )
    prepend_register_store(node, saved_right_node, right_register);
  if ( saved_auxiliary_node )
    prepend_register_store(node, saved_auxiliary_node, auxiliary_register);
  if ( loaded_register_mask )
  {
    if ( left_node )
      select_expression(left_node, 0, 0, 0, 0, 0);
    select_expression(node, wanted_rule, assignment_return_flag, 0, 0, 0);
  }
  return node_replaced;
}

int emit_instruction(
        SdsInstructionRule **rule_list,
        SdsExpression *node,
        SdsInstructionRule *wanted_rule,
        unsigned int flags)
{
  int right_opcode_for_rule;
  struct SdsInstructionRule **next_right_rule;
  struct SdsInstructionRule *right_rule_probe;
  int type_selector;
  SdsExpression *left_node;
  unsigned int consider_auxiliary_operand;
  int required_temporary_count;
  SdsInstructionRule **next_parent_rule;
  struct InstructionChoice best = {0};
  int restricted_condition_mode;
  int wanted_register;
  unsigned int allow_normalization_fallback;
  SdsInstructionRule *candidate_rule;
  unsigned int operand_match_flags;
  SdsMatchResult left_match = {0};
  SdsMatchResult right_match = {0};
  int opcode;
  SdsExpression *right_node;
  int node_type_class_bit;
  unsigned int remaining_flags;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_inst_aplist_0x_en, rule_list);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x, wanted_rule, flags);
    dump_expression_node((int)codegen_expression_root);
  }
  consider_auxiliary_operand = flags & M68K_SELECT_AUXILIARY_OPERAND;
  allow_normalization_fallback = flags & M68K_SELECT_TRY_NORMALIZATION;
  remaining_flags = flags & ~M68K_SELECT_TRY_NORMALIZATION;
  if ( !rule_list )
    report_internal_error(str_inst_0);
  opcode = (char)node->opcode;
  if ( wanted_rule
    && (opcode == EXPR_ASSIGN && node->left_operand->opcode == EXPR_REGISTER
     || ((unsigned short)register_type_class_masks[wanted_rule->opcode_dependent_aux]
       & (unsigned short)backend_opcode_register_classes[opcode]) != 0) )
  {
    wanted_register = wanted_rule->opcode_dependent_aux;
  }
  else
  {
    wanted_register = -1;
  }
  if ( opcode == EXPR_TEST_VALUE || opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER || opcode == EXPR_TEST_BIT )
    operand_match_flags = 0;
  else
    operand_match_flags = M68K_MATCH_ALLOW_DESTRUCTIVE_OPERAND;
  restricted_condition_mode = (opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER)
      && (node->comparison_options & M68K_COMPARE_ALLOW_MODE_DEPENDENT_RULES) == 0;
  left_node = node->left_operand;
  right_node = node->right_operand;
  type_selector = backend_type_class(&node->type_header);
  node_type_class_bit = 1 << type_selector;
  if ( type_selector == M68K_TYPE_CLASS_AGGREGATE_OR_MEMBER_POINTER )
    type_selector = backend_query_type_selector(&node->type_header);
  else
    type_selector = 0;
  if ( opcode == EXPR_ASSIGN )
  {
    if ( left_node->opcode == EXPR_REGISTER && left_node->register_id == (unsigned int)-1 )
    {
      if ( right_node->opcode == EXPR_REGISTER
        && (register_masks[right_node->register_id] & registers_taken) == 0 )
      {
        replace_expression_value(node, right_node);
        return 1;
      }
    }
  }
  if ( opcode == EXPR_PUSH_ARGUMENT && ccm_internal_stack_adjustment )
  {
    if ( !compiler_options.disable_effective_address_push
      && simple_address_operand(node->left_operand)
      && backend_match_operand_rule_list(&pea_push_rule_list, node, 0, -1, 0) )
    {
      backend_context_register_mask = 0;
    }
    else
    {
      backend_context_register_mask = ccm_internal_stack_adjustment;
    }
  }
  else
  {
    backend_context_register_mask = 0;
  }
  /* Try parent rules in table order. Snapshot the shared operand state before
   matching the right operand. */
  for ( next_parent_rule = rule_list; *next_parent_rule; ++next_parent_rule )
  {
    candidate_rule = *next_parent_rule;
    if ( (candidate_rule->type_class_mask & node_type_class_bit) == 0 || type_selector && !lib_strchr(type_selector_sets[candidate_rule->size_set], type_selector) )
      continue;
    if ( restricted_condition_mode && candidate_rule->opcode_dependent_aux == M68K_COMPARE_RULE_MODE_DEPENDENT )
      continue;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
    {
      right_opcode_for_rule = (char)right_node->opcode;
      for ( next_right_rule = candidate_rule->right_rule_list; ; ++next_right_rule )
      {
        right_rule_probe = *next_right_rule;
        if ( !right_rule_probe
          || (char)right_rule_probe->node_opcode == right_opcode_for_rule
          || right_rule_probe->node_opcode == SDS_RULE_DELEGATE
          || right_rule_probe->node_opcode == EXPR_REGISTER
          || right_rule_probe->node_opcode == EXPR_NO_VALUE )
        {
          break;
        }
      }
      if ( !right_rule_probe )
        continue;
    }
    if ( backend_match_operand_rule_list(candidate_rule->left_rule_list, left_node, 0, wanted_register, operand_match_flags) )
    {
      left_match.expansion = backend_save_operand_text(matched_operand.expansion);
      left_match.register_mask = matched_operand.register_mask;
      left_match.matched_type = matched_operand.matched_type;
      left_match.score = (SdsMatchScore){.affinity = 1};
    }
    else
    {
      if ( !matched_operand.deferred_node
        || matched_operand.deferred_node == left_node
        && (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
        && matched_operand.deferred_node->opcode == EXPR_NO_VALUE )
      {
        continue;
      }
      left_match.expansion = 0;
      left_match.register_mask = matched_operand.register_mask;
      left_match.deferred_node = matched_operand.deferred_node;
      left_match.deferred_rule = matched_operand.deferred_rule;
      left_match.score = matched_operand.score;
      if ( matched_operand.deferred_node == left_node && operand_match_flags )
      {
        if ( !left_match.score.affinity )
          left_match.score.affinity = -1;
        if ( left_match.deferred_rule == wanted_rule )
          left_match.score.affinity = left_match.score.affinity + 1;
      }
    }
    right_match.register_mask = 0;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
    {
      if ( backend_match_operand_rule_list(candidate_rule->right_rule_list, right_node, left_match.register_mask, -1, consider_auxiliary_operand | operand_match_flags) )
      {
        right_match.expansion = backend_save_operand_text(matched_operand.expansion);
        right_match.register_mask = matched_operand.register_mask;
        right_match.matched_type = matched_operand.matched_type;
        right_match.score = (SdsMatchScore){.affinity = 1};
      }
      else
      {
        if ( !matched_operand.deferred_node )
        {
          if ( left_match.expansion )
            backend_release_operand_text((int)left_match.expansion);
          continue;
        }
        right_match.expansion = 0;
        right_match.register_mask = matched_operand.register_mask;
        right_match.deferred_node = matched_operand.deferred_node;
        right_match.deferred_rule = matched_operand.deferred_rule;
        right_match.score = matched_operand.score;
      }
    }
    if ( !consider_auxiliary_operand || !matched_auxiliary_operand.deferred_node )
      matched_auxiliary_operand.register_mask = 0;
    required_temporary_count = backend_count_required_temporaries(
            candidate_rule->temporary_selector_or_busy_preserve,
            right_match.register_mask | left_match.register_mask | matched_auxiliary_operand.register_mask);
    if ( required_temporary_count == -1 || required_temporary_count && (remaining_flags & M68K_SELECT_REQUIRE_DIRECT_MATCH) != 0 )
    {
      if ( left_match.expansion )
        backend_release_operand_text((int)left_match.expansion);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
      {
        if ( right_match.expansion )
          backend_release_operand_text((int)right_match.expansion);
      }
    }
    else
    {
      if ( left_match.expansion
        && ((backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 || right_match.expansion)
        && (!required_temporary_count || (remaining_flags & M68K_SELECT_OPERANDS_LOADED) != 0)
        && (candidate_rule->temporary_selector_or_busy_preserve != TEMPORARY_DISABLED || (remaining_flags & (M68K_SELECT_REQUIRE_DIRECT_MATCH | M68K_SELECT_OPERANDS_LOADED)) != 0) )
      {
        return emit_matched_rule(node, candidate_rule, opcode, remaining_flags,
                                 left_node, right_node, &left_match, &right_match);
      }
      if ( left_match.expansion )
        backend_release_operand_text((int)left_match.expansion);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && right_match.expansion )
        backend_release_operand_text((int)right_match.expansion);
      if ( !best.rule
        || required_temporary_count < best.temporary_count
        || required_temporary_count == best.temporary_count
        && (candidate_rule->temporary_selector_or_busy_preserve != TEMPORARY_DISABLED || (remaining_flags & M68K_SELECT_OPERANDS_LOADED) != 0)
        && (best.left.score.affinity < left_match.score.affinity
         || best.left.score.affinity == left_match.score.affinity
         && (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0
         && (best.right.score.affinity < right_match.score.affinity
          || best.right.score.affinity == right_match.score.affinity && consider_auxiliary_operand && matched_auxiliary_operand.score.affinity > best.auxiliary.score.affinity)) )
      {
        best.rule = candidate_rule;
        best.temporary_count = required_temporary_count;
        best.left.expansion = left_match.expansion;
        best.right.expansion = right_match.expansion;
        best.left.deferred_node = left_match.deferred_node;
        best.right.deferred_node = right_match.deferred_node;
        best.left.deferred_rule = left_match.deferred_rule;
        best.right.deferred_rule = right_match.deferred_rule;
        best.left.score = left_match.score;
        best.right.score = right_match.score;
        if ( consider_auxiliary_operand )
        {
          best.auxiliary.expansion = matched_auxiliary_operand.expansion;
          best.auxiliary.deferred_node = matched_auxiliary_operand.deferred_node;
          best.auxiliary.deferred_rule = matched_auxiliary_operand.deferred_rule;
          best.auxiliary.score = matched_auxiliary_operand.score;
        }
      }
    }
  }
  backend_context_register_mask = 0;
  if ( remaining_flags & M68K_SELECT_REQUIRE_DIRECT_MATCH )
    fail_instruction_selection(node);
  if ( allow_normalization_fallback &&
       (!best.rule || best.rule->node_opcode == EXPR_REGISTER ||
        (best.rule->node_opcode == EXPR_PUSH_ARGUMENT && !expression_has_indirection(node))) &&
       prepare_unmatched_operands(node, opcode) )
    return emit_instruction(rule_list, node, wanted_rule, remaining_flags);
  if ( !best.rule )
    return retry_with_materialized_operands(rule_list, node, wanted_rule, left_node, right_node,
                                            opcode, remaining_flags);

  return emit_deferred_rule(node, wanted_rule, left_node, opcode, &best, remaining_flags);
}
