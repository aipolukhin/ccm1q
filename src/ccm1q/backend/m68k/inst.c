/* Match the operand against the instruction rules.
 * Rule order, short-circuit order, signed opcode reads, packed low/high scores,
 * unknown snapshot words and recursive operand swapping are preserved.
 */
#include "ccm_matcher_views.h"
#include "compiler_operators.h"
#include "options_file.h"
#include "instruction_rules.h"
extern int lib_printf(const char *const Format, ...);
extern char str_inst_aplist_0x_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_wantpl_0x_flags_0x[];
extern int __cdecl dump_expression_node(int);
extern SdsTypeHeader *codegen_expression_root;
extern int __cdecl ccm_template_error(char *Source);
extern char str_inst_0[];
extern short register_type_class_masks[];
extern int __cdecl backend_type_class(SdsTypeHeader *node_or_type_view);
extern int __cdecl backend_query_type_selector(SdsTypeHeader *node_or_type_view);
extern int __cdecl backend_copy_header8(unsigned int *, unsigned int *);
extern void __cdecl backend_copy_node48(ccm1q_expression_view *destination, ccm1q_expression_view *saved_assignment_source);
extern unsigned int backend_register_masks[24];
extern int backend_blocked_register_mask;
extern int backend_context_register_mask;
extern unsigned int ccm_internal_stack_adjustment;
extern int __cdecl simple_address_operand(SdsExpression *node);
extern int __cdecl backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int flags);
extern SdsInstructionRule *pea_push_rule_list;
extern char *__cdecl lib_strchr(const char *Str, int type_selector);
extern char *__cdecl backend_save_operand_text(char *Source);
extern char *backend_operand_text;
extern int backend_operand_mask;
extern unsigned int backend_operand_header_words[2];
extern int backend_pending_node_bits;
extern int backend_pending_rule_bits;
extern int backend_pending_score_bits;
extern void __cdecl backend_release_operand_text(int);
extern int backend_auxiliary_operand_mask;
extern int backend_auxiliary_node_bits;
extern int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask);
extern char str_inst_using_plate_0x_rbusy_0x[];
extern unsigned int ccm_busy_register_mask;
extern SdsTypeHeader ccm_left_header;
extern SdsTypeHeader ccm_right_header;
extern void __cdecl close_call_spills(int);
extern unsigned int __cdecl backend_expand_rule_template(SdsInstructionRule *record, SdsExpression *node, unsigned int excluded_mask, char *left_buffer, char *right_buffer);
extern int __cdecl save_registers(int);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl rputs(const char *, FILE *File);
extern char ccm_output_storage;
extern int __cdecl restore_registers(int);
extern int __cdecl check_output_stream(int);
extern unsigned int __cdecl ccm_bind_special_temporary(int, SdsTypeHeader *);
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);
extern int __cdecl invalidate_reuse_through(int);
extern int __cdecl invalidate_memory_class(int write_type_class);
extern int __cdecl trkadd(unsigned int, SdsExpression *);
extern void __cdecl ccm_release_tree_registers(int);
extern char str_return_from_inst_en_0x[];
extern char str_paren_colon_newline[];
extern int __cdecl header_is_bit_field(unsigned char *);
extern SdsReuseEntry *__cdecl invalidate_flagged_expressions(unsigned short);
extern char str_inst_data[];
extern void __cdecl strip_operators(ccm1q_expression_view *);
extern int backend_auxiliary_operand_text;
extern int backend_auxiliary_rule_bits;
extern int backend_auxiliary_score_bits;
extern int __cdecl report_message_0x29(char *Source);
extern char str_coding[];
extern FILE *__cdecl side_expression(int, int, FILE *Stream);
extern FILE error_output_file;
extern char str_inst_no_match_and_not_crunched[];
extern SdsInstructionRule *__cdecl select_push_operand_rule(void);
extern int __cdecl backend_normalize_and_lower_node(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern char str_inst_notcrunched[];
extern int __cdecl expression_has_indirection(SdsExpression *);
extern char str_inst_no_match_or_almost_match_f[];
extern int __cdecl split_compound_assignment(SdsExpression *);
extern int __cdecl test_bit_field(SdsExpression *destination, int);
extern int __cdecl assign_bit_field(SdsExpression *);
extern char str_inst_last_gasp_try_moving_to_me[];
extern void __cdecl backend_materialize_expression(SdsExpression *node, int mode);
extern int __cdecl is_direct_operand_opcode(int);
extern SdsExpression *__cdecl backend_clone_expression_form(ccm1q_expression_view *, int);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int __cdecl ccm_is_temporary_register_node(int);
extern int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int);
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask);
extern SdsExpression *__cdecl ccm_make_register_store(unsigned int *, unsigned int);
extern int __cdecl find_register_node(SdsExpression *node, int);
extern SdsExpression *__cdecl prepend_register_store(SdsExpression *node, SdsExpression *destination, unsigned int register_id);
int __cdecl backend_match_parent_rule_list(SdsInstructionRule **rule_list, SdsExpression *node, SdsInstructionRule *wanted_rule, unsigned int flags);

int __cdecl backend_match_parent_rule_list(
        SdsInstructionRule **rule_list,
        SdsExpression *node,
        SdsInstructionRule *wanted_rule,
        unsigned int flags)
{
  int destination_type_class;
  SdsInstructionRule *push_operand_rule;
  short condition_operand_swap_score;
  short right_auxiliary_swap_score;
  short left_auxiliary_swap_score;
  short left_right_swap_score;
  SdsExpression *saved_right_node;
  unsigned char right_register;
  SdsExpression *saved_left_node;
  SdsExpression *saved_auxiliary_node;
  unsigned char auxiliary_register;
  unsigned char left_register;
  ccm1q_expression_view *saved_destination_operand;
  unsigned int loaded_register_mask;
  int materialized_operand;
  unsigned int destination_operand_slot;
  int right_opcode_for_assignment;
  unsigned int preserved_register_mask;
  int right_opcode_for_rule;
  struct SdsInstructionRule **next_right_rule;
  struct SdsInstructionRule *right_rule_probe;
  char *left_operand_text;
  unsigned int left_operand_mask;
  unsigned int left_header_words[2];
  SdsExpression *pending_left_node;
  SdsInstructionRule *pending_left_rule;
  int left_score;
  int type_selector;
  int operand_opcode;
  SdsExpression *left_node;
  backend_match_state32 best_right_match;
  unsigned int consider_auxiliary_operand;
  int required_temporary_count;
  SdsInstructionRule **next_parent_rule;
  SdsInstructionRule *best_parent_rule;
  backend_match_state32 best_auxiliary_match;
  int restricted_condition_mode;
  int wanted_register;
  unsigned int allow_normalization_fallback;
  char *right_operand_text;
  int right_operand_mask;
  unsigned int right_header_words[2];
  int pending_right_node;
  int pending_right_rule;
  int right_score;
  SdsTypeHeader *node_or_type_view;
  backend_match_state32 best_left_match;
  SdsExpression *rewritten_operand;
  SdsInstructionRule *candidate_rule;
  unsigned int operand_match_flags;
  char replace_assignment_with_register;
  int opcode;
  SdsExpression *right_node;
  SdsInstructionRule *single_rule_list[2];
  int node_replaced;
  int node_type_class_bit;
  unsigned int assignment_return_flag;
  int best_temporary_count;
  unsigned int request_value_flag;
  unsigned int remaining_flags;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_inst_aplist_0x_en, rule_list);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x, wanted_rule, flags);
    dump_expression_node((int)codegen_expression_root);
  }
  replace_assignment_with_register = 0;
  consider_auxiliary_operand = flags & 2;
  request_value_flag = flags & 1;
  assignment_return_flag = flags & 0x10;
  allow_normalization_fallback = flags & 0x100;
  remaining_flags = flags & 0xFFFFFEFF;
  next_parent_rule = rule_list;
  if ( !rule_list )
    ccm_template_error(str_inst_0);
  node_or_type_view = &node->type_header;
  opcode = (char)node->opcode;
  if ( wanted_rule
    && (opcode == EXPR_ASSIGN && CCM1Q_BYTE_2(BACKEND_LEFT_CARRIER(node_or_type_view)[1].kind_or_flags) == 10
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
    operand_match_flags = 32;
  restricted_condition_mode = (opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER) && ((int)BACKEND_THIRD_CARRIER(node_or_type_view) & 1) == 0;
  left_node = (SdsExpression *)BACKEND_LEFT_CARRIER(node_or_type_view);
  right_node = (SdsExpression *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_or_type_view);
  type_selector = backend_type_class(node_or_type_view);
  node_type_class_bit = 1 << type_selector;
  if ( type_selector == 19 )
    type_selector = backend_query_type_selector(node_or_type_view);
  else
    type_selector = 0;
  if ( opcode == EXPR_ASSIGN )
  {
    node_or_type_view = &left_node->type_header;
    if ( left_node->opcode == EXPR_REGISTER && BACKEND_LEFT_CARRIER(node_or_type_view) == (SdsDerivationEntry *)-1 )
    {
      node_or_type_view = &right_node->type_header;
      if ( right_node->opcode == EXPR_REGISTER
        && (backend_register_masks[(int)BACKEND_LEFT_CARRIER(node_or_type_view)] & backend_blocked_register_mask) == 0 )
      {
        node_or_type_view = &node->type_header;
        backend_copy_header8(left_header_words, node);
        backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)right_node);
        backend_copy_header8(node_or_type_view, left_header_words);
        return 1;
      }
    }
  }
  if ( opcode == EXPR_PUSH_ARGUMENT && ccm_internal_stack_adjustment )
  {
    if ( !compiler_options.disable_effective_address_push
      && simple_address_operand((SdsExpression *)node->value_or_left)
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
  best_parent_rule = 0;
  /* Visit parent rules in original table order. Each recursive match updates
   * the shared eight-word operand state; snapshot it before trying the right. */
  while ( 1 )
  {
    candidate_rule = *next_parent_rule;
    if ( !candidate_rule )
      break;
    if ( (candidate_rule->type_class_mask & node_type_class_bit) == 0 || type_selector && !lib_strchr(type_selector_sets[candidate_rule->size_set], type_selector) )
      goto try_next_parent_rule;
    if ( restricted_condition_mode && candidate_rule->opcode_dependent_aux == 1 )
      goto try_next_parent_rule;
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
        goto try_next_parent_rule;
    }
    if ( backend_match_operand_rule_list(candidate_rule->left_rule_list, left_node, 0, wanted_register, operand_match_flags) )
    {
      left_operand_text = backend_save_operand_text(backend_operand_text);
      left_operand_mask = backend_operand_mask;
      backend_copy_header8(left_header_words, backend_operand_header_words);
      CCM1Q_LOW_U16(left_score) = 1;
    }
    else
    {
      if ( !backend_pending_node_bits
        || (SdsExpression *)backend_pending_node_bits == left_node
        && (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
        && *(unsigned char *)(backend_pending_node_bits + 10) == 14 )
      {
        goto try_next_parent_rule;
      }
      left_operand_text = 0;
      left_operand_mask = backend_operand_mask;
      pending_left_node = (SdsExpression *)backend_pending_node_bits;
      pending_left_rule = (SdsInstructionRule *)backend_pending_rule_bits;
      left_score = backend_pending_score_bits;
      if ( (SdsExpression *)backend_pending_node_bits == left_node && operand_match_flags )
      {
        if ( !(unsigned short)left_score )
          CCM1Q_LOW_U16(left_score) = -1;
        if ( pending_left_rule == wanted_rule )
          CCM1Q_LOW_U16(left_score) = left_score + 1;
      }
    }
    right_operand_mask = 0;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
    {
      if ( backend_match_operand_rule_list(candidate_rule->right_rule_list, right_node, left_operand_mask, -1, consider_auxiliary_operand | operand_match_flags) )
      {
        right_operand_text = backend_save_operand_text(backend_operand_text);
        right_operand_mask = backend_operand_mask;
        backend_copy_header8(right_header_words, backend_operand_header_words);
        CCM1Q_LOW_U16(right_score) = 1;
      }
      else
      {
        if ( !backend_pending_node_bits )
        {
          if ( left_operand_text )
            backend_release_operand_text((int)left_operand_text);
          goto try_next_parent_rule;
        }
        right_operand_text = 0;
        right_operand_mask = backend_operand_mask;
        pending_right_node = backend_pending_node_bits;
        pending_right_rule = backend_pending_rule_bits;
        right_score = backend_pending_score_bits;
      }
    }
    if ( !consider_auxiliary_operand || !backend_auxiliary_node_bits )
      backend_auxiliary_operand_mask = 0;
    required_temporary_count = backend_count_required_temporaries(
            candidate_rule->temporary_selector_or_busy_preserve,
            right_operand_mask | left_operand_mask | backend_auxiliary_operand_mask);
    if ( required_temporary_count == -1 || required_temporary_count && (remaining_flags & 0x40) != 0 )
    {
      if ( left_operand_text )
        backend_release_operand_text((int)left_operand_text);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
      {
        if ( right_operand_text )
          backend_release_operand_text((int)right_operand_text);
      }
    }
    else
    {
      if ( left_operand_text
        && ((backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 || right_operand_text)
        && (!required_temporary_count || (remaining_flags & 4) != 0)
        && (candidate_rule->temporary_selector_or_busy_preserve != 255 || (remaining_flags & 0x44) != 0) )
      {
        if ( compiler_options.trace_instruction_selection )
          lib_printf(str_inst_using_plate_0x_rbusy_0x, candidate_rule, ccm_busy_register_mask);
        node_replaced = 0;
        backend_copy_header8(&ccm_left_header, left_header_words);
        backend_copy_header8(&ccm_right_header, right_header_words);
        close_call_spills((int)node);
        preserved_register_mask = backend_expand_rule_template(
                                                       candidate_rule,
                                                       node,
                                                       right_operand_mask | left_operand_mask | backend_auxiliary_operand_mask,
                                                       left_operand_text,
                                                       right_operand_text);
        if ( preserved_register_mask )
        {
          save_registers(preserved_register_mask);
          if ( --asm_output->_cnt < 0 )
            lib_flsbuf(10, asm_output);
          else
            *asm_output->_ptr++ = 10;
        }
        rputs(&ccm_output_storage, asm_output);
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
          node_or_type_view = &left_node->type_header;
          if ( left_node->opcode == EXPR_REGISTER )
          {
            if ( opcode == EXPR_ASSIGN )
              ccm_bind_special_temporary((int)BACKEND_LEFT_CARRIER(node_or_type_view), &right_node->type_header);
            else
              backend_invalidate_register_mask(backend_register_masks[(int)BACKEND_LEFT_CARRIER(node_or_type_view)]);
          }
          else
          {
            if ( BACKEND_NODE_OPCODE(node_or_type_view) == 19 && (BACKEND_NODE_FLAGS(node_or_type_view) & 3) != 0 )
            {
              invalidate_reuse_through((int)left_node);
            }
            else if ( (BACKEND_NODE_FLAGS(node_or_type_view) & 4) != 0 )
            {
              invalidate_memory_class((int)node_or_type_view[5].derivation_table);
            }
            else
            {
              destination_type_class = backend_type_class(node_or_type_view);
              invalidate_memory_class(destination_type_class);
            }
            if ( opcode == EXPR_ASSIGN && right_node->opcode == EXPR_REGISTER )
              trkadd(right_node->value_or_left, left_node);
          }
        }
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
        {
          backend_release_operand_text((int)right_operand_text);
          if ( opcode == EXPR_ASSIGN && !assignment_return_flag && (!request_value_flag || !candidate_rule->opcode_dependent_aux) )
          {
            right_opcode_for_assignment = (char)right_node->opcode;
            if ( right_opcode_for_assignment == 10 || right_opcode_for_assignment == 8 )
            {
              node_or_type_view = &left_node->type_header;
              if ( !header_is_bit_field(left_node)
                && BACKEND_NODE_OPCODE(node_or_type_view) != 10
                && (BACKEND_NODE_OPCODE(node_or_type_view) != 19 || (BACKEND_NODE_FLAGS(node_or_type_view) & 1) == 0) )
              {
                node_replaced = 1;
                backend_release_operand_text((int)left_operand_text);
                ccm_release_tree_registers((int)left_node);
                node_or_type_view = &node->type_header;
                backend_copy_header8(left_header_words, node);
                backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)right_node);
                backend_copy_header8(node_or_type_view, left_header_words);
return_after_node_replacement:
                backend_context_register_mask = 0;
                if ( compiler_options.trace_instruction_selection )
                {
                  lib_printf(str_return_from_inst_en_0x);
                  print_hex_word(&debug_output_file, (int)node);
                  lib_printf(str_paren_colon_newline);
                  dump_expression_node((int)codegen_expression_root);
                }
                return node_replaced;
              }
            }
          }
          ccm_release_tree_registers((int)right_node);
        }
        backend_release_operand_text((int)left_operand_text);
        if ( opcode == EXPR_PUSH_ARGUMENT )
        {
          if ( ccm_internal_stack_adjustment )
          {
            backend_invalidate_register_mask(ccm_internal_stack_adjustment);
            invalidate_flagged_expressions(8u);
          }
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = EXPR_NO_VALUE;
        }
        else if ( opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER )
        {
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = EXPR_CONDITION_CODES;
          BACKEND_LEFT_CARRIER(node_or_type_view) = 0;
        }
        else if ( opcode == EXPR_TEST_VALUE || opcode == EXPR_TEST_BIT || request_value_flag && candidate_rule->opcode_dependent_aux )
        {
          ccm_release_tree_registers((int)left_node);
          node_or_type_view = &node->type_header;
          node->opcode = EXPR_CONDITION_CODES;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)candidate_rule->opcode_dependent_aux;
          if ( !BACKEND_LEFT_CARRIER(node_or_type_view) )
            ccm_template_error(str_inst_data);
        }
        else
        {
          strip_operators((ccm1q_expression_view *)left_node);
          node_or_type_view = &node->type_header;
          backend_copy_header8(left_header_words, node);
          backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)left_node);
          backend_copy_header8(node_or_type_view, left_header_words);
        }
        goto return_after_node_replacement;
      }
      if ( left_operand_text )
        backend_release_operand_text((int)left_operand_text);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && right_operand_text )
        backend_release_operand_text((int)right_operand_text);
      if ( !best_parent_rule
        || required_temporary_count < best_temporary_count
        || required_temporary_count == best_temporary_count
        && (candidate_rule->temporary_selector_or_busy_preserve != 255 || (remaining_flags & 4) != 0)
        && (CCM1Q_LOW_I16(best_left_match.packed_score) < (short)left_score
         || CCM1Q_LOW_I16(best_left_match.packed_score) == (short)left_score
         && (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0
         && (CCM1Q_LOW_I16(best_right_match.packed_score) < (short)right_score
          || CCM1Q_LOW_I16(best_right_match.packed_score) == (short)right_score && consider_auxiliary_operand && (short)backend_auxiliary_score_bits > CCM1Q_LOW_I16(best_auxiliary_match.packed_score))) )
      {
        best_parent_rule = candidate_rule;
        best_temporary_count = required_temporary_count;
        best_left_match.operand_text_address = left_operand_text;
        best_right_match.operand_text_address = right_operand_text;
        best_left_match.matched_node_address = pending_left_node;
        best_right_match.matched_node_address = pending_right_node;
        best_left_match.matched_rule_address = pending_left_rule;
        best_right_match.matched_rule_address = pending_right_rule;
        best_left_match.packed_score = left_score;
        best_right_match.packed_score = right_score;
        if ( consider_auxiliary_operand )
        {
          best_auxiliary_match.operand_text_address = backend_auxiliary_operand_text;
          best_auxiliary_match.matched_node_address = backend_auxiliary_node_bits;
          best_auxiliary_match.matched_rule_address = backend_auxiliary_rule_bits;
          best_auxiliary_match.packed_score = backend_auxiliary_score_bits;
        }
      }
    }
try_next_parent_rule:
    ++next_parent_rule;
  }
  backend_context_register_mask = 0;
  if ( (remaining_flags & 0x40) == 0 )
    goto consider_normalization_fallback;
  while ( 1 )
  {
    report_message_0x29(str_coding);
    side_expression((int)node, 0, &error_output_file);
    ccm_template_error(str_coding);
consider_normalization_fallback:
    if ( allow_normalization_fallback && (!best_parent_rule || best_parent_rule->node_opcode == EXPR_REGISTER || best_parent_rule->node_opcode == EXPR_PUSH_ARGUMENT && !expression_has_indirection(node)) )
    {
      if ( compiler_options.trace_instruction_selection )
        lib_printf(str_inst_no_match_and_not_crunched);
      if ( opcode == EXPR_PUSH_ARGUMENT )
      {
        rewritten_operand = (SdsExpression *)node->value_or_left;
        operand_opcode = (char)rewritten_operand->opcode;
        if ( (backend_opcode_class_flags[operand_opcode] & EXPR_CLASS_LEAF) == 0 && operand_opcode != EXPR_INDIRECTION )
        {
          if ( ccm_internal_stack_adjustment && simple_address_operand(rewritten_operand) )
          {
            push_operand_rule = select_push_operand_rule();
            backend_normalize_and_lower_node(rewritten_operand, push_operand_rule, 0, 0, 33, 0);
          }
          else
          {
            backend_normalize_and_lower_node(rewritten_operand, 0, 0, 0, 33, 0);
          }
          return backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
        }
      }
      else if ( opcode == EXPR_ASSIGN )
      {
        rewritten_operand = (SdsExpression *)node->high_word_or_right;
        operand_opcode = (char)rewritten_operand->opcode;
        if ( (backend_opcode_class_flags[operand_opcode] & EXPR_CLASS_LEAF) == 0 && operand_opcode != EXPR_INDIRECTION )
        {
          destination_operand_slot = node->value_or_left;
          backend_normalize_and_lower_node(rewritten_operand, 0, 0, 0, 51, (int *)&destination_operand_slot);
          backend_normalize_and_lower_node(
            (SdsExpression *)node->value_or_left,
            0,
            16,
            0,
            51,
            0);
          return backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
        }
      }
      else
      {
        ccm_template_error(str_inst_notcrunched);
      }
    }
    if ( best_parent_rule )
      break;
    materialized_operand = 0;
    if ( compiler_options.trace_instruction_selection )
      lib_printf(str_inst_no_match_or_almost_match_f);
    if ( opcode == EXPR_TEST_BIT )
    {
      node->opcode = EXPR_BITWISE_AND;
      backend_normalize_and_lower_node(node, 0, request_value_flag | 8, 0, 0, 0);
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
          operand_opcode = *(char *)(right_node->high_word_or_right + 10);
          if ( is_direct_operand_opcode(operand_opcode) )
          {
            backend_materialize_expression((SdsExpression *)right_node->high_word_or_right, 0);
            materialized_operand = 1;
          }
        }
        operand_opcode = *(char *)(right_node->value_or_left + 10);
        if ( !materialized_operand && is_direct_operand_opcode(operand_opcode) )
        {
          backend_materialize_expression((SdsExpression *)right_node->value_or_left, 0);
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
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 && operand_opcode == EXPR_REGISTER && left_node->value_or_left != -1 )
      {
        pending_left_node = backend_clone_expression_form((ccm1q_expression_view *)left_node, 0);
        if ( left_node->opcode == EXPR_REGISTER )
          backend_materialize_expression(left_node, 0);
        backend_copy_header8(left_header_words, node);
        rewritten_operand = make_node(opcode, (unsigned int)left_node, (unsigned int)right_node, left_header_words);
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_ASSIGN;
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)pending_left_node;
        BACKEND_RIGHT_WORD(node_or_type_view) = rewritten_operand;
        backend_match_parent_rule_list(rule_list, rewritten_operand, 0, remaining_flags & 0xFFFFFFFE);
        backend_normalize_and_lower_node(node, wanted_rule, assignment_return_flag, 0, 0, 0);
        return 0;
      }
      backend_materialize_expression(left_node, 0);
      materialized_operand = 1;
    }
    if ( materialized_operand )
    {
      backend_match_parent_rule_list(rule_list, node, wanted_rule, remaining_flags);
      return 0;
    }
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
    && !best_left_match.operand_text_address
    && (SdsExpression *)best_left_match.matched_node_address == left_node
    && !ccm_is_temporary_register_node((int)left_node) )
  {
    CCM1Q_HIGH_U16(best_left_match.packed_score) = 1;
    replace_assignment_with_register = 1;
  }
  if ( !best_left_match.operand_text_address && *(unsigned char *)(best_left_match.matched_rule_address + 5) == 14 && (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
    saved_destination_operand = (ccm1q_expression_view *)backend_clone_expression_form((ccm1q_expression_view *)node->value_or_left, 0);
  else
    saved_destination_operand = 0;
  CCM1Q_LOW_U16(backend_auxiliary_score_bits) = 0;
  CCM1Q_LOW_U16(right_score) = 0;
  CCM1Q_LOW_U16(left_score) = 0;
  if ( !best_left_match.operand_text_address )
  {
    if ( *(unsigned char *)(best_left_match.matched_rule_address + 5) == 14 )
      CCM1Q_LOW_U16(left_score) = *(unsigned char *)(best_left_match.matched_rule_address + 6) + 1;
    else
      CCM1Q_LOW_U16(left_score) = -1;
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && !best_right_match.operand_text_address )
  {
    CCM1Q_LOW_U16(right_score) = *(unsigned char *)(best_right_match.matched_rule_address + 5) == 14 ? *(unsigned char *)(best_right_match.matched_rule_address + 6) + 1 : -1;
    if ( consider_auxiliary_operand && best_auxiliary_match.matched_node_address )
    {
      if ( *(unsigned char *)(best_auxiliary_match.matched_rule_address + 5) == 14 )
        CCM1Q_LOW_U16(backend_auxiliary_score_bits) = *(unsigned char *)(best_auxiliary_match.matched_rule_address + 6) + 1;
      else
        CCM1Q_LOW_U16(backend_auxiliary_score_bits) = -1;
    }
  }
  saved_auxiliary_node = 0;
  saved_right_node = 0;
  saved_left_node = 0;
  loaded_register_mask = 0;
  if ( (unsigned short)left_score )
  {
    if ( CCM1Q_HIGH_U16(best_left_match.packed_score) )
    {
      saved_left_node = backend_clone_expression_form((ccm1q_expression_view *)best_left_match.matched_node_address, 0);
      left_register = *(unsigned char *)(best_left_match.matched_rule_address + 6);
      loaded_register_mask = backend_register_masks[left_register];
      if ( replace_assignment_with_register )
      {
        if ( opcode == EXPR_ASSIGN )
        {
          ccm_release_tree_registers(best_left_match.matched_node_address);
          node_or_type_view = (SdsTypeHeader *)best_left_match.matched_node_address;
          *(unsigned char *)(best_left_match.matched_node_address + 10) = 10;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)-1;
        }
      }
    }
  }
  if ( (unsigned short)right_score && CCM1Q_HIGH_U16(best_right_match.packed_score) )
  {
    saved_right_node = backend_clone_expression_form((ccm1q_expression_view *)best_right_match.matched_node_address, 0);
    right_register = *(unsigned char *)(best_right_match.matched_rule_address + 6);
    loaded_register_mask |= backend_register_masks[right_register];
  }
  if ( (unsigned short)backend_auxiliary_score_bits && CCM1Q_HIGH_U16(best_auxiliary_match.packed_score) )
  {
    saved_auxiliary_node = backend_clone_expression_form((ccm1q_expression_view *)best_auxiliary_match.matched_node_address, 0);
    auxiliary_register = *(unsigned char *)(best_auxiliary_match.matched_rule_address + 6);
    loaded_register_mask |= backend_register_masks[auxiliary_register];
  }
  /* Scores are two16-bit fields; keep signed ordering and whole32B swaps. */
  if ( (short)left_score > 0 && (short)right_score > 0 && (short)left_score < (short)right_score )
  {
    left_right_swap_score = left_score;
    CCM1Q_LOW_U16(left_score) = right_score;
    CCM1Q_LOW_U16(right_score) = left_right_swap_score;
    ccm_copy_bytes_forward(&backend_operand_text, &best_left_match, 0x20u);
    ccm_copy_bytes_forward(&best_left_match, &best_right_match, sizeof(best_left_match));
    ccm_copy_bytes_forward(&best_right_match, &backend_operand_text, sizeof(best_right_match));
  }
  if ( (short)left_score > 0 && (short)backend_auxiliary_score_bits > 0 && (short)backend_auxiliary_score_bits > (short)left_score )
  {
    left_auxiliary_swap_score = left_score;
    CCM1Q_LOW_U16(left_score) = backend_auxiliary_score_bits;
    CCM1Q_LOW_U16(backend_auxiliary_score_bits) = left_auxiliary_swap_score;
    ccm_copy_bytes_forward(&backend_operand_text, &best_left_match, 0x20u);
    ccm_copy_bytes_forward(&best_left_match, &best_auxiliary_match, sizeof(best_left_match));
    ccm_copy_bytes_forward(&best_auxiliary_match, &backend_operand_text, sizeof(best_auxiliary_match));
  }
  if ( (short)right_score > 0 && (short)backend_auxiliary_score_bits > 0 && (short)backend_auxiliary_score_bits > (short)right_score )
  {
    right_auxiliary_swap_score = right_score;
    CCM1Q_LOW_U16(right_score) = backend_auxiliary_score_bits;
    CCM1Q_LOW_U16(backend_auxiliary_score_bits) = right_auxiliary_swap_score;
    ccm_copy_bytes_forward(&backend_operand_text, &best_right_match, 0x20u);
    ccm_copy_bytes_forward(&best_right_match, &best_auxiliary_match, sizeof(best_right_match));
    ccm_copy_bytes_forward(&best_auxiliary_match, &backend_operand_text, sizeof(best_auxiliary_match));
  }
  if ( (opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER) && (right_score & 0x8000u) != 0 && (left_score & 0x8000u) != 0 )
  {
    condition_operand_swap_score = left_score;
    CCM1Q_LOW_U16(left_score) = right_score;
    CCM1Q_LOW_U16(right_score) = condition_operand_swap_score;
    ccm_copy_bytes_forward(&backend_operand_text, &best_left_match, 0x20u);
    ccm_copy_bytes_forward(&best_left_match, &best_right_match, sizeof(best_left_match));
    ccm_copy_bytes_forward(&best_right_match, &backend_operand_text, sizeof(best_right_match));
  }
  type_selector = (short)backend_auxiliary_score_bits;
  if ( (unsigned short)backend_auxiliary_score_bits )
    load((SdsInstructionRule *)best_auxiliary_match.matched_rule_address, (SdsExpression *)best_auxiliary_match.matched_node_address, 0);
  if ( (unsigned short)right_score )
    load((SdsInstructionRule *)best_right_match.matched_rule_address, (SdsExpression *)best_right_match.matched_node_address, 0);
  if ( (unsigned short)left_score )
    load((SdsInstructionRule *)best_left_match.matched_rule_address, (SdsExpression *)best_left_match.matched_node_address, 0);
  if ( type_selector && *(unsigned char *)(best_auxiliary_match.matched_rule_address + 5) == 10 )
    load((SdsInstructionRule *)best_auxiliary_match.matched_rule_address, (SdsExpression *)best_auxiliary_match.matched_node_address, 0);
  if ( (unsigned short)right_score && *(unsigned char *)(best_right_match.matched_rule_address + 5) == 10 )
    load((SdsInstructionRule *)best_right_match.matched_rule_address, (SdsExpression *)best_right_match.matched_node_address, 0);
  if ( (unsigned short)left_score && *(unsigned char *)(best_left_match.matched_rule_address + 5) == 10 )
    load((SdsInstructionRule *)best_left_match.matched_rule_address, (SdsExpression *)best_left_match.matched_node_address, 0);
  ccm_busy_register_mask &= ~loaded_register_mask;
  backend_blocked_register_mask |= loaded_register_mask;
  single_rule_list[0] = best_parent_rule;
  single_rule_list[1] = 0;
  if ( loaded_register_mask )
    remaining_flags &= ~1u;
  node_replaced = backend_match_parent_rule_list(single_rule_list, node, wanted_rule, remaining_flags | 4);
  if ( !node_replaced && saved_destination_operand && opcode != EXPR_PUSH_ARGUMENT && node->opcode != EXPR_CONDITION_CODES )
  {
    node_or_type_view = &node->type_header;
    backend_copy_header8(left_header_words, node);
    backend_copy_node48((ccm1q_expression_view *)node_or_type_view, saved_destination_operand);
    backend_copy_header8(node_or_type_view, left_header_words);
  }
  backend_blocked_register_mask &= ~loaded_register_mask;
  invalidate_dependency_mask(loaded_register_mask);
  ccm_busy_register_mask |= loaded_register_mask;
  left_node = 0;
  if ( replace_assignment_with_register )
  {
    rewritten_operand = ccm_make_register_store(saved_left_node, left_register);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
  }
  else if ( saved_left_node )
  {
    rewritten_operand = (SdsExpression *)find_register_node(node, left_register);
    if ( rewritten_operand )
    {
      left_node = ccm_make_register_store(saved_left_node, left_register);
      node_or_type_view = &rewritten_operand->type_header;
      backend_copy_node48((ccm1q_expression_view *)rewritten_operand, (ccm1q_expression_view *)left_node);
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
      backend_normalize_and_lower_node(left_node, 0, 0, 0, 0, 0);
    backend_normalize_and_lower_node(node, wanted_rule, assignment_return_flag, 0, 0, 0);
  }
  return node_replaced;
}
