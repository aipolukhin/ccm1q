/* Select operand forms and registers for the expression tree. */


#include "ccm_backend_views.h"
#include "compiler_operators.h"
#include "options_file.h"
#include "instruction_rules.h"
extern int lib_printf(const char *const Format, ...);
extern char str_crunch_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_wantpl_0x_flags_0x_jump[];
extern int __cdecl dump_expression_node(int);
extern SdsTypeHeader *codegen_expression_root;
extern int __cdecl set_rule_mode(int);
extern int get_state();
extern int __cdecl reads_volatile(SdsTypeHeader *snapshot_node);
extern int __cdecl find_reused_register(unsigned int, int, int, int, int);
extern void __cdecl backend_copy_node48(ccm1q_expression_view *conversion_type, ccm1q_expression_view *source_type);
extern int poll_break();
extern int poll_break_counter;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *snapshot_node);
extern int __cdecl integer_class_of_size(int object_size);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl backend_copy_header8(unsigned int *, unsigned int *);
extern unsigned int int_type_header[2];
extern int __cdecl backend_type_class(SdsTypeHeader *snapshot_node);
extern void __cdecl crunch_node_operands(SdsExpression *node);
extern SdsExpression *__cdecl ccm_make_register_load(unsigned int *, unsigned int);
extern char backend_normalized_opcodes[];
extern int __cdecl register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id);
extern int __cdecl binary_float_conversion(int opcode, int left_type_class, int right_type_class);
extern int __cdecl unary_conversion_none(int ignored_opcode, int ignored_type_class);
extern int __cdecl backend_prepare_register_rule(SdsInstructionRule *record, int allow_busy_special);
extern int __cdecl ccm_is_address_register_id(int operand_register_id);
extern int __cdecl simple_address_operand(SdsExpression *node);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int __cdecl ccm_is_temporary_register_node(int);
extern short register_type_class_masks[];
extern SdsExpression *__cdecl backend_clone_expression_form(ccm1q_expression_view *, int);
extern char split_constant_compound_assignments;
extern int __cdecl unary_float_conversion(int opcode, int type_class);
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl operand_reusable(int);
extern int __cdecl rule_register_supports(int, char);
extern int __cdecl backend_match_parent_rule_list(SdsInstructionRule **records, SdsExpression *node, SdsInstructionRule *wanted_record, unsigned int class_size_or_flags);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *snapshot_node, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl ccm_same_expression(int, int);
extern int pending_stack_pop_bytes;
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
extern void __cdecl backend_begin_saved_codegen_context();
extern void backend_end_saved_codegen_context();
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern SdsExpression *__cdecl make_comparison_expression(int, SdsExpression *, SdsExpression *node);
extern unsigned int backend_register_masks[24];
extern int backend_blocked_register_mask;
extern int __cdecl ccm_template_error(char *Source);
extern char str_crunch_notcrunched[];
extern char ccm_drop_left_fragment;
extern int __cdecl types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *snapshot_node);
extern int __cdecl backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output);
extern SdsInstructionRule **__cdecl backend_condition_preparation_rules();
extern int __cdecl spill_temporary_register(int);
extern int __cdecl ccm_any_register_rule_free(SdsInstructionRule **records);
extern void backend_prepare_codegen_state();
extern SdsInstructionRule **__cdecl backend_alternate_preparation_rules();
extern int condition_code_map[];
extern SdsDerivationEntry *__cdecl test_condition(ccm1q_expression_view *, int *);
extern void __cdecl backend_materialize_expression(SdsExpression *node, int mode);
extern int last_statement_symbol;
extern void __cdecl ccm_release_tree_registers(int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source_type, SdsTypeHeader *conversion_type);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern char str_bad_non_register_return[];
extern int __cdecl header_is_void(unsigned char *);
extern unsigned int scratch_registers_used;
extern unsigned int scratch_registers;
extern int ccm_note_call_clobbers(void);
extern int __cdecl invalidate_memory_class(int write_type_class);
extern unsigned int char_type_class;
extern char str_bad_non_register_return_value[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *snapshot_node);
extern char str_crunch_no_barg[];
extern char *__cdecl format_number(char *stack_offset_text, unsigned int, int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_stk[];
extern unsigned int ccm_internal_stack_adjustment;
extern void __cdecl emit_stack_pop(int);
extern char __cdecl ccm_pragma_warning(char *Source);
extern char str_eqmark_found_in_tree[];
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_crunch[];
extern int __cdecl constant_condition(int, unsigned char *);
extern int branch_always_code;
extern int condition_never_code;
extern int ccm_condition_text;
extern char *branch_condition_names[];
extern SdsInstructionRule **__cdecl condition_rule_list(int type_class);
extern int __cdecl backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int class_size_or_flags);
extern unsigned int ccm_busy_register_mask;
extern int backend_pending_rule_bits;
extern int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int);
extern int backend_pending_node_bits;
extern char str_crunch_3[];
extern void __cdecl backend_invalidate_register_mask(unsigned int invalidated_mask);
extern int __cdecl rputs(const char *, FILE *File);
extern char *backend_operand_text;
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_ternary_node(unsigned char, unsigned int, unsigned int, unsigned int, unsigned int *);
extern int ccm_new_internal_name_id();
extern void *__cdecl negate_in_place(void *);
extern void __cdecl jump_on_condition(int, int, char *Source);
extern char str_empty_inverted_jump[4];
extern int __cdecl jump_pair_first_label(int);
extern char str_empty_second_operand_jump[4];
extern int __cdecl jump_pair_second_label(int);
extern void __cdecl clear_and_jump(int, int, char *Source);
extern char str_empty_always_jump[4];
extern int __cdecl emit_label_symbol(int, int);
extern char str_empty_selected_jump[4];
extern SdsExpression *__cdecl effects_of(int);
extern char str_empty_inverted_jump_2[4];
extern SdsInstructionRule *__cdecl backend_select_arm_result_rule(int type_class, int *requires_nonregister_path);
extern int __cdecl store_arm_through_rule(SdsInstructionRule *rule, SdsExpression *arm);
extern char str_empty_join_jump[4];
extern int __cdecl float_constant_label(SdsTypeHeader *snapshot_node, unsigned int *);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern char literal_fold_mode;
extern int __cdecl ccm_header_is_floating(unsigned char *);
int __cdecl ccm_normalize_and_lower_node(SdsExpression *node, SdsInstructionRule *rule, int request_flags, int *jump_pair, int context_opcode, int *context_operand_slot);

int __cdecl ccm_normalize_and_lower_node(
        SdsExpression *node,
        SdsInstructionRule *rule,
        int request_flags,
        int *jump_pair,
        int context_opcode,
        int *context_operand_slot)
{
  SdsExpression *copied_operand;
  int queried_type_class_1;
  int queried_type_class_2;
  int queried_type_class_3;
  int queried_type_class_4;
  SdsExpression *folded_operand;
  int return_type_class;
  ccm1q_expression_view *inverted_condition_node;
  void *inverted_condition_opaque1;
  int first_jump_label;
  int second_jump_label;
  void *inverted_condition_opaque2;
  int second_arm_type_class;
  int third_arm_type_class;
  SdsExpression *snapshot_copy_node;
  SdsExpression *zero_value_node;
  SdsExpression *one_value_node;
  SdsExpression *typed_one_value_node;
  int result;
  int branch_label_argument1;
  int branch_label_argument2;
  SdsExpression *typed_zero_value_node;
  int selected_jump_label;
  int can_swap_operands;
  SdsDerivationEntry *literal_derivation_carrier;
  char condition_probe[4];
  int third_arm_carrier;
  SdsDerivationEntry *second_arm_carrier;
  char stack_offset_text[12];
  unsigned int function_descriptor_word;
  char needs_hidden_result;
  SdsInstructionRule **preparation_rule_list;
  int *jump_work_pointer;
  int jump_pair_work[2];
  SdsInstructionRule **records;
  int auxiliary_output;
  SdsDerivationEntry *condition_carrier;
  char saved_parent_mode;
  int keep_assignment_node;
  SdsInstructionRule *rhs_wanted_rule;
  SdsInstructionRule *lhs_wanted_rule;
  SdsInstructionRule *prepared_child_rule;
  ccm1q_expression_view *temporary_assignment_node;
  int constant_bit_mask;
  SdsDerivationEntry *nested_operand_carrier;
  SdsTypeHeader *nested_right_type_view;
  ccm1q_u32 constant_operand_word;
  SdsTypeHeader *swapped_type_view;
  ccm1q_u32 other_operand_word;
  SdsTypeHeader *swapped_left_type_view;
  int children_prepared;
  int use_rhs_rule_list;
  SdsExpression *false_value_node;
  int right_type_class;
  int third_or_mode_word;
  int other_opcode;
  SdsExpression *operand_node;
  int saved_operand_predicate;
  SdsInstructionRule **condition_rules;
  int constant_fold_candidate;
  int first_type_class;
  int selection_flags;
  bool track_node_context;
  SdsTypeHeader conversion_type;
  unsigned int class_size_or_flags;
  SavedStackAdjustment saved_context;
  char restore_policy_on_exit;
  SdsTypeHeader *node_or_type_view;
  int requires_nonregister_path;
  SdsTypeHeader source_type;
  int replacement_opcode;
  int allowed_register_mask;
  SdsTypeHeader *third_arm_type_view;
  int join_label;
  SdsInstructionRuleView *result_rule_view;
  int opcode;
  SdsExpression *rewritten_operand;
  SdsExpression *second_operand_node;
  int branch_label;
  int operand_register_id;
  ccm1q_expression_view snapshot_node;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_crunch_en);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x_jump, rule, request_flags, jump_pair, context_opcode, context_operand_slot);
    dump_expression_node((int)codegen_expression_root);
  }
  if ( compiler_options.select_volatile_instruction_rules )
  {
    if ( get_state() || !reads_volatile(&node->type_header) )
    {
      restore_policy_on_exit = 0;
    }
    else
    {
      restore_policy_on_exit = 1;
      set_rule_mode(1);
    }
  }
  track_node_context = context_opcode != EXPR_CALL_WITH_RESULT_ADDRESS || !context_operand_slot || (SdsExpression *)*context_operand_slot != node;
  if ( track_node_context )
  {
    if ( context_operand_slot )
      find_reused_register((unsigned int)node, request_flags & 0x10, 0, context_opcode, *context_operand_slot == (unsigned int)node);
    else
      find_reused_register((unsigned int)node, request_flags & 0x10, 0, context_opcode, 0);
  }
  backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
  /* Iterate in-place opcode/operand rewrites; reload the48-byte snapshot
   * after each mutation. Only the+ / comparison paths have named semantics
   * in the handoff; other numeric opcode cases stay explicit. */
  while ( 1 )
  {
    while ( 1 )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      opcode = (char)snapshot_node.opcode;
      if ( (backend_opcode_class_flags[(char)snapshot_node.opcode] & EXPR_CLASS_LEAF) != 0 || opcode == EXPR_INDIRECTION )
        break;
      children_prepared = 0;
      use_rhs_rule_list = 0;
      if ( opcode == EXPR_ADD
        && *(unsigned char *)(snapshot_node.value_or_left + 10) == 16
        && *(unsigned char *)(snapshot_node.high_word_or_right + 10) != 16 )
      {
        node_or_type_view = &node->type_header;
        node->value_or_left = snapshot_node.high_word_or_right;
        BACKEND_RIGHT_WORD(node_or_type_view) = snapshot_node.value_or_left;
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      if ( (request_flags & 1) != 0 && opcode == EXPR_BITWISE_AND )
      {
        while ( 1 )
        {
          node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left;
          other_operand_word = snapshot_node.high_word_or_right;
          if ( *(unsigned char *)(snapshot_node.value_or_left + 10) != 8
            || (BACKEND_NODE_FLAGS(node_or_type_view) & 8) != 0 )
          {
            if ( *(unsigned char *)(other_operand_word + 10) != 8 || (*(unsigned short *)(other_operand_word + 8) & 8) != 0 )
              break;
            swapped_left_type_view = node_or_type_view;
            node_or_type_view = (SdsTypeHeader *)other_operand_word;
            other_operand_word = (ccm1q_u32)swapped_left_type_view;
          }
          class_size_or_flags = backend_type_size_bytes((SdsTypeHeader *)&snapshot_node);
          if ( (int)class_size_or_flags < 2
            || ((-1 << (4 * class_size_or_flags)) & (int)BACKEND_LEFT_CARRIER(node_or_type_view)) != 0
            || get_state()
            && *(unsigned char *)(other_operand_word + 10) != 10
            && (*(unsigned char *)(other_operand_word + 10) != 25 || *(unsigned char *)(*(unsigned int *)(other_operand_word + 28) + 10) != 10) )
          {
            break;
          }
          conversion_type.derivation_count = 0;
          conversion_type.kind_qualifiers = integer_class_of_size((int)class_size_or_flags >> 1);
          if ( !conversion_type.kind_qualifiers )
            break;
          if ( (snapshot_node.type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
            conversion_type.kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
          rewritten_operand = backend_copy_expression_node(&snapshot_node);
          rewritten_operand = backend_convert_expression_type(rewritten_operand, &conversion_type);
          node_or_type_view = &node->type_header;
          backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          if ( (char)snapshot_node.opcode != opcode )
          {
            opcode = (char)snapshot_node.opcode;
            break;
          }
        }
      }
      if ( (request_flags & 1) != 0 && (backend_opcode_class_flags[opcode] & EXPR_CLASS_COMPARISON) != 0 )
      {
        while ( 1 )
        {
          node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left;
          constant_operand_word = snapshot_node.high_word_or_right;
          if ( *(unsigned char *)(snapshot_node.value_or_left + 10) != 83 )
          {
            swapped_type_view = node_or_type_view;
            node_or_type_view = (SdsTypeHeader *)constant_operand_word;
            constant_operand_word = (ccm1q_u32)swapped_type_view;
          }
          if ( BACKEND_NODE_OPCODE(node_or_type_view) != 83
            || *(unsigned char *)(constant_operand_word + 10) != 8
            || (*(unsigned short *)(constant_operand_word + 8) & 8) != 0 )
          {
            break;
          }
          nested_operand_carrier = BACKEND_LEFT_CARRIER(node_or_type_view);
          nested_right_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
          if ( CCM1Q_BYTE_2(nested_operand_carrier[1].kind_or_flags) != 8 || (nested_operand_carrier[1].kind_or_flags & 8) != 0 )
          {
            if ( BACKEND_NODE_OPCODE(nested_right_type_view) != 8 || (BACKEND_NODE_FLAGS(nested_right_type_view) & 8) != 0 )
              break;
            swapped_type_view = (SdsTypeHeader *)nested_operand_carrier;
            nested_operand_carrier = (SdsDerivationEntry *)nested_right_type_view;
            nested_right_type_view = swapped_type_view;
          }
          class_size_or_flags = backend_type_size_bytes((SdsTypeHeader *)&snapshot_node);
          if ( (int)class_size_or_flags < 2 )
            break;
          constant_bit_mask = -1 << (4 * class_size_or_flags);
          if ( (*(unsigned int *)(constant_operand_word + 28) & constant_bit_mask) != 0
            || (BACKEND_LEFT_WORD((SdsTypeHeader *)nested_operand_carrier) & constant_bit_mask) != 0
            || get_state()
            && BACKEND_NODE_OPCODE(nested_right_type_view) != 10
            && (BACKEND_NODE_OPCODE(nested_right_type_view) != 25 || CCM1Q_BYTE_2(BACKEND_LEFT_CARRIER(nested_right_type_view)[1].kind_or_flags) != 10) )
          {
            break;
          }
          conversion_type.derivation_count = 0;
          conversion_type.kind_qualifiers = integer_class_of_size((int)class_size_or_flags >> 1);
          if ( !conversion_type.kind_qualifiers )
            break;
          conversion_type.kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
          snapshot_node.value_or_left = (ccm1q_u32)backend_convert_expression_type(
                                                      (SdsExpression *)snapshot_node.value_or_left,
                                                      &conversion_type);
          snapshot_node.high_word_or_right = (ccm1q_u32)backend_convert_expression_type(
                                                      (SdsExpression *)snapshot_node.high_word_or_right,
                                                      &conversion_type);
          backend_copy_header8(&snapshot_node, &conversion_type);
          backend_copy_node48((ccm1q_expression_view *)node, &snapshot_node);
        }
      }
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 || opcode == EXPR_INDIRECTION )
        break;
      if ( (request_flags & 1) != 0 && (request_flags & 8) == 0 )
      {
        if ( opcode == EXPR_BITWISE_AND && backend_parent_rules_by_opcode[EXPR_TEST_BIT] )
        {
          node_or_type_view = &node->type_header;
          opcode = 66;
          node->opcode = EXPR_TEST_BIT;
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
        }
        else if ( opcode == EXPR_ADD )
        {
          node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
          if ( *(unsigned char *)(snapshot_node.high_word_or_right + 10) == 16 )
          {
            backend_copy_header8(&conversion_type, node_or_type_view);
            backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)BACKEND_LEFT_CARRIER(node_or_type_view));
            backend_copy_header8(node_or_type_view, &conversion_type);
            node_or_type_view = &node->type_header;
            opcode = 87;
            node->opcode = EXPR_NOT_EQUAL;
            backend_copy_header8(node_or_type_view, int_type_header);
            backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          }
        }
      }
      class_size_or_flags = backend_type_class((SdsTypeHeader *)&snapshot_node);
      node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left;
      first_type_class = backend_type_class((SdsTypeHeader *)snapshot_node.value_or_left);
      if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
        operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
      else
        operand_register_id = -1;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
        right_type_class = backend_type_class((SdsTypeHeader *)snapshot_node.high_word_or_right);
      if ( backend_normalized_opcodes[opcode]
        && (opcode == EXPR_CONVERT && register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
         || (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && binary_float_conversion(opcode, first_type_class, right_type_class)
         || (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 && unary_conversion_none(opcode, first_type_class)) )
      {
        crunch_node_operands(node);
        use_rhs_rule_list = 1;
        children_prepared = 1;
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = ccm_make_register_load(rewritten_operand, 0xFFFFFFFF);
        node_or_type_view = &node->type_header;
        backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
        opcode = 51;
      }
      if ( rule && rule->node_opcode == EXPR_REGISTER && ccm_is_address_register_id(rule->opcode_dependent_aux) && simple_address_operand(node) )
      {
        backend_prepare_register_rule(rule, 0);
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = ccm_make_register_load(rewritten_operand, rule->opcode_dependent_aux);
        backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
        ccm_normalize_and_lower_node(node, rule, request_flags, 0, context_opcode, context_operand_slot);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
        break;
      }
      if ( backend_normalized_opcodes[opcode] || opcode == EXPR_COMPARE && (snapshot_node.third_or_mode & 2) != 0 )
      {
        if ( ccm_is_address_register_id(-1) )
        {
          if ( simple_address_operand(node) )
          {
            if ( context_opcode == EXPR_ASSIGN )
            {
              if ( context_operand_slot )
              {
                node_or_type_view = (SdsTypeHeader *)*context_operand_slot;
                if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
                {
                  if ( ccm_is_address_register_id((int)BACKEND_LEFT_CARRIER(node_or_type_view)) )
                  {
                    backend_copy_header8(&conversion_type, node_or_type_view);
                    copied_operand = backend_copy_expression_node(node_or_type_view);
                    temporary_assignment_node = (ccm1q_expression_view *)make_node(EXPR_ASSIGN, (unsigned int)copied_operand, (unsigned int)node, &conversion_type);
                    ccm_normalize_and_lower_node((SdsExpression *)temporary_assignment_node, 0, request_flags, 0, 51, context_operand_slot);
                    backend_copy_node48((ccm1q_expression_view *)node, temporary_assignment_node);
                    backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
                    opcode = (char)snapshot_node.opcode;
                    children_prepared = 1;
                    if ( (backend_opcode_class_flags[(char)snapshot_node.opcode] & EXPR_CLASS_LEAF) != 0 )
                      break;
                  }
                }
              }
            }
          }
        }
        if ( backend_normalized_opcodes[opcode] || opcode == EXPR_COMPARE && (snapshot_node.third_or_mode & 2) != 0 )
        {
          if ( opcode == EXPR_ADD || opcode == EXPR_MULTIPLY || opcode == EXPR_BITWISE_AND || opcode == EXPR_BITWISE_XOR || opcode == EXPR_BITWISE_OR )
          {
            other_opcode = *(char *)(snapshot_node.high_word_or_right + 10);
            if ( other_opcode != EXPR_REGISTER && other_opcode != EXPR_NEGATE && other_opcode != EXPR_CONSTANT )
            {
              if ( *(unsigned char *)(snapshot_node.value_or_left + 10) == 10
                || (!track_node_context
                  ? (can_swap_operands = 0)
                  : (can_swap_operands = find_reused_register(snapshot_node.value_or_left, request_flags & 0x10, 1, (char)snapshot_node.opcode, 1) != -1),
                    can_swap_operands) )
              {
                node_or_type_view = &node->type_header;
                node->value_or_left = snapshot_node.high_word_or_right;
                BACKEND_RIGHT_WORD(node_or_type_view) = snapshot_node.value_or_left;
                backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
              }
            }
          }
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
          {
            class_size_or_flags = *(char *)(snapshot_node.value_or_left + 10);
            if ( class_size_or_flags == 8 || class_size_or_flags == 12 )
            {
              ccm_normalize_and_lower_node(
                (SdsExpression *)snapshot_node.high_word_or_right,
                0,
                0,
                0,
                (char)snapshot_node.opcode,
                (int *)&snapshot_node.value_or_left);
              if ( track_node_context )
                find_reused_register(snapshot_node.value_or_left, request_flags & 0x10, 0, (char)snapshot_node.opcode, 1);
              children_prepared = 1;
            }
          }
          if ( ccm_is_temporary_register_node(snapshot_node.value_or_left) )
          {
            rewritten_operand = (SdsExpression *)snapshot_node.value_or_left;
          }
          else if ( (opcode == EXPR_ADD || opcode == EXPR_BITWISE_AND || opcode == EXPR_BITWISE_OR || opcode == EXPR_BITWISE_XOR)
                 && ccm_is_temporary_register_node(snapshot_node.high_word_or_right) )
          {
            rewritten_operand = (SdsExpression *)snapshot_node.high_word_or_right;
            node->high_word_or_right = snapshot_node.value_or_left;
          }
          else
          {
            rewritten_operand = ccm_make_register_load((unsigned int *)snapshot_node.value_or_left, 0xFFFFFFFF);
          }
          if ( opcode == EXPR_COMPARE )
            opcode = 65;
          else
            opcode = backend_normalized_opcodes[opcode];
          node_or_type_view = &node->type_header;
          node->opcode = opcode;
          BACKEND_NODE_FLAGS(node_or_type_view) = 0;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)rewritten_operand;
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          if ( children_prepared )
          {
            prepared_child_rule = rule;
            if ( !rule
              || (CCM1Q_LOW_U16(allowed_register_mask) = backend_opcode_register_classes[opcode], !(unsigned short)allowed_register_mask)
              || ((unsigned short)register_type_class_masks[rule->opcode_dependent_aux] & (unsigned short)allowed_register_mask) == 0 )
            {
              prepared_child_rule = 0;
            }
            ccm_normalize_and_lower_node(
              (SdsExpression *)snapshot_node.value_or_left,
              prepared_child_rule,
              16,
              0,
              (char)snapshot_node.opcode,
              0);
          }
        }
      }
      if ( split_constant_compound_assignments )
      {
        if ( opcode != EXPR_ASSIGN && (backend_opcode_class_flags[opcode] & EXPR_CLASS_ASSIGNMENT) != 0 )
        {
          other_opcode = *(char *)(snapshot_node.high_word_or_right + 10);
          if ( (backend_opcode_class_flags[other_opcode] & EXPR_CLASS_LEAF) != 0
            && *(unsigned char *)(snapshot_node.value_or_left + 10) == 19
            && track_node_context
            && find_reused_register(snapshot_node.value_or_left, request_flags & 0x10, 2, (char)snapshot_node.opcode, 1) != -1 )
          {
            rewritten_operand = backend_copy_expression_node(&snapshot_node);
            snapshot_node.high_word_or_right = (ccm1q_u32)rewritten_operand;
            snapshot_node.opcode = EXPR_ASSIGN;
            snapshot_node.flags = 0;
            snapshot_node.value_or_left = (ccm1q_u32)backend_clone_expression_form(
                                                        (ccm1q_expression_view *)snapshot_node.value_or_left,
                                                        0);
            backend_copy_node48((ccm1q_expression_view *)node, &snapshot_node);
            opcode = 51;
            if ( track_node_context )
              find_reused_register(rewritten_operand->value_or_left, request_flags & 0x10, 0, (char)rewritten_operand->opcode, 1);
          }
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
        other_opcode = *(char *)(snapshot_node.high_word_or_right + 10);
        if ( other_opcode == EXPR_NEGATE || other_opcode == EXPR_COMPLEMENT )
        {
          if ( *(unsigned char *)(snapshot_node.value_or_left + 10) == 10
            || (queried_type_class_1 = backend_type_class(node_or_type_view), unary_float_conversion(other_opcode, queried_type_class_1)) )
          {
            if ( backend_normalized_opcodes[other_opcode] )
            {
              second_operand_node = (SdsExpression *)snapshot_node.high_word_or_right;
              node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
              *(unsigned char *)(snapshot_node.high_word_or_right + 10) = 51;
              BACKEND_RIGHT_WORD(node_or_type_view) = BACKEND_LEFT_CARRIER(node_or_type_view);
              backend_copy_header8(node_or_type_view, &snapshot_node);
              BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)snapshot_node.value_or_left;
              node_or_type_view = &node->type_header;
              node->opcode = backend_normalized_opcodes[other_opcode];
              opcode = BACKEND_NODE_OPCODE_SIGNED(node_or_type_view);
              BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)second_operand_node;
              backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
            }
          }
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        second_operand_node = (SdsExpression *)snapshot_node.high_word_or_right;
        node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
        if ( backend_normalized_opcodes[*(char *)(snapshot_node.high_word_or_right + 10)] )
        {
          saved_operand_predicate = header_is_bit_field(&snapshot_node);
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          opcode = (char)snapshot_node.opcode;
          class_size_or_flags = backend_type_class((SdsTypeHeader *)&snapshot_node);
          node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left;
          first_type_class = backend_type_class((SdsTypeHeader *)snapshot_node.value_or_left);
          if ( BACKEND_NODE_OPCODE(node_or_type_view) == 10 )
            operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
          else
            operand_register_id = -1;
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
            right_type_class = backend_type_class((SdsTypeHeader *)snapshot_node.high_word_or_right);
          if ( (opcode == EXPR_CONVERT && !saved_operand_predicate && (class_size_or_flags = register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)) != 0
             || (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0
             && (class_size_or_flags = binary_float_conversion(opcode, first_type_class, right_type_class)) != 0
             || (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 && (class_size_or_flags = unary_conversion_none(opcode, first_type_class)) != 0)
            && (class_size_or_flags == 1 || operand_reusable((int)node)) )
          {
            crunch_node_operands(second_operand_node);
            if ( track_node_context )
              find_reused_register(node->value_or_left, 1, 0, (char)node->opcode, 1);
            use_rhs_rule_list = 1;
            children_prepared = 1;
          }
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
          opcode = (char)snapshot_node.opcode;
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left;
        if ( *(unsigned char *)(snapshot_node.value_or_left + 10) == 10 )
        {
          operand_register_id = (int)BACKEND_LEFT_CARRIER(node_or_type_view);
          other_opcode = *(char *)(snapshot_node.high_word_or_right + 10);
          if ( operand_register_id != -1 && ((backend_opcode_class_flags[other_opcode] & EXPR_CLASS_BINARY) != 0 || other_opcode == EXPR_CONVERT) )
          {
            replacement_opcode = backend_normalized_opcodes[other_opcode];
            if ( replacement_opcode )
            {
              if ( ((unsigned short)backend_opcode_register_classes[replacement_opcode]
                  & (unsigned short)register_type_class_masks[operand_register_id]) != 0
                && operand_reusable((int)node)
                && (!ccm_is_address_register_id(operand_register_id) || !simple_address_operand((SdsExpression *)snapshot_node.high_word_or_right)) )
              {
                node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
                second_operand_node = *(SdsExpression **)(snapshot_node.high_word_or_right + 28);
                first_type_class = backend_type_class(&second_operand_node->type_header);
                if ( other_opcode != EXPR_CONVERT )
                {
                  third_arm_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
                  right_type_class = backend_type_class(third_arm_type_view);
                }
                operand_node = (SdsExpression *)snapshot_node.value_or_left;
                backend_copy_header8(&conversion_type, (unsigned int *)snapshot_node.value_or_left);
                class_size_or_flags = backend_type_class(&conversion_type);
                if ( other_opcode == EXPR_CONVERT
                  && !register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
                  && (queried_type_class_2 = backend_type_class((SdsTypeHeader *)&snapshot_node), queried_type_class_2 == class_size_or_flags)
                  && (queried_type_class_3 = backend_type_class((SdsTypeHeader *)snapshot_node.high_word_or_right), queried_type_class_3 == class_size_or_flags)
                  && rule_register_supports(operand_register_id, first_type_class)
                  || other_opcode != EXPR_CONVERT
                  && right_type_class == first_type_class
                  && (class_size_or_flags == first_type_class
                   || (conversion_type.kind_qualifiers ^= CCM1Q_TYPE_UNSIGNED,
                       queried_type_class_4 = backend_type_class(&conversion_type),
                       queried_type_class_4 == first_type_class))
                  && !binary_float_conversion(other_opcode, first_type_class, right_type_class) )
                {
                  backend_copy_header8(&conversion_type, second_operand_node);
                  backend_copy_header8(operand_node, &conversion_type);
                  operand_node = make_node(EXPR_ASSIGN, (unsigned int)operand_node, (unsigned int)second_operand_node, &conversion_type);
                  node_or_type_view = &node->type_header;
                  opcode = replacement_opcode;
                  node->opcode = replacement_opcode;
                  BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)operand_node;
                  if ( other_opcode != EXPR_CONVERT )
                    BACKEND_RIGHT_WORD(node_or_type_view) = third_arm_type_view;
                  backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
                }
              }
            }
          }
        }
      }
      /* Dispatch an existing rule list after preparing its operands. */
      if ( backend_parent_rules_by_opcode[opcode] && opcode != EXPR_CALL_NO_ARGUMENTS && opcode != EXPR_CALL_WITH_RESULT_ADDRESS )
      {
        if ( opcode == EXPR_ADD_ASSIGN )
        {
          if ( backend_parent_rules_by_opcode[EXPR_SUBTRACT_ASSIGN] )
          {
            second_operand_node = (SdsExpression *)snapshot_node.high_word_or_right;
            if ( *(unsigned char *)(snapshot_node.high_word_or_right + 10) == 16 )
            {
              node_or_type_view = &node->type_header;
              opcode = 53;
              node->opcode = EXPR_SUBTRACT_ASSIGN;
              backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
              node_or_type_view = &second_operand_node->type_header;
              backend_copy_header8(&conversion_type, second_operand_node);
              third_arm_type_view = (SdsTypeHeader *)BACKEND_LEFT_CARRIER(node_or_type_view);
              backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)third_arm_type_view);
              backend_copy_header8(node_or_type_view, &conversion_type);
            }
          }
        }
        class_size_or_flags = request_flags & 0x51;
        if ( use_rhs_rule_list )
        {
          class_size_or_flags |= 2u;
          backend_match_parent_rule_list(
            backend_parent_rules_by_opcode[*(char *)(snapshot_node.high_word_or_right + 10)],
            node,
            rule,
            class_size_or_flags);
        }
        else
        {
          constant_fold_candidate = opcode == EXPR_TEST_VALUE || opcode == EXPR_COMPARE;
          selection_flags = 0;
          if ( children_prepared
            || (opcode == EXPR_PUSH_ARGUMENT || opcode == EXPR_ASSIGN)
            && (opcode != EXPR_PUSH_ARGUMENT || (other_opcode = *(char *)(snapshot_node.value_or_left + 10), (backend_opcode_class_flags[other_opcode] & EXPR_CLASS_CALL) == 0))
            && (opcode != EXPR_PUSH_ARGUMENT || (snapshot_node.flags & 0x40) == 0)
            && (opcode != EXPR_ASSIGN || ccm_is_address_register_id(-1) && simple_address_operand((SdsExpression *)snapshot_node.high_word_or_right)) )
          {
            if ( !children_prepared )
              selection_flags = 256;
          }
          else
          {
            if ( opcode == EXPR_ASSIGN
              && (node_or_type_view = (SdsTypeHeader *)snapshot_node.value_or_left,
                  *(unsigned char *)(snapshot_node.value_or_left + 10) == 10)
              && BACKEND_LEFT_CARRIER(node_or_type_view) == (SdsDerivationEntry *)-1 )
            {
              rhs_wanted_rule = rule;
            }
            else
            {
              rhs_wanted_rule = 0;
            }
            if ( opcode == EXPR_ASSIGN )
            {
              keep_assignment_node = !ccm_qualifier_test((SdsTypeHeader *)&snapshot_node, 0x80u, 2u)
                 || !ccm_same_expression(snapshot_node.high_word_or_right, snapshot_node.value_or_left);
              ccm_normalize_and_lower_node(
                (SdsExpression *)snapshot_node.high_word_or_right,
                rhs_wanted_rule,
                0,
                0,
                (char)snapshot_node.opcode,
                (int *)&snapshot_node.value_or_left);
              if ( keep_assignment_node )
              {
                if ( ccm_same_expression(snapshot_node.high_word_or_right, snapshot_node.value_or_left) )
                {
                  backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)snapshot_node.value_or_left);
                  backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
                  break;
                }
              }
            }
            lhs_wanted_rule = rule;
            if ( !rule
              || (CCM1Q_LOW_U16(allowed_register_mask) = backend_opcode_register_classes[opcode], !(unsigned short)allowed_register_mask)
              || ((unsigned short)register_type_class_masks[rule->opcode_dependent_aux] & (unsigned short)allowed_register_mask) == 0 )
            {
              lhs_wanted_rule = 0;
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              saved_context.byte_count = pending_stack_pop_bytes;
              saved_context.region_begin = stack_pop_region_begin;
              saved_context.region_end = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            ccm_normalize_and_lower_node(
              (SdsExpression *)snapshot_node.value_or_left,
              lhs_wanted_rule,
              !constant_fold_candidate ? 0x10 : 0,
              0,
              (char)snapshot_node.opcode,
              0);
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_context.byte_count;
              stack_pop_region_begin = saved_context.region_begin;
              stack_pop_region_end = saved_context.region_end;
            }
            if ( opcode != EXPR_ASSIGN && (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
              ccm_normalize_and_lower_node(
                (SdsExpression *)snapshot_node.high_word_or_right,
                rhs_wanted_rule,
                0,
                0,
                (char)snapshot_node.opcode,
                (int *)&snapshot_node.value_or_left);
            if ( opcode == EXPR_ASSIGN && (!ccm_is_address_register_id(-1) || !simple_address_operand((SdsExpression *)snapshot_node.high_word_or_right)) )
              selection_flags = 256;
          }
          if ( constant_fold_candidate
            && *(unsigned char *)(snapshot_node.value_or_left + 10) == 8
            && (*(unsigned short *)(snapshot_node.value_or_left + 8) & 8) == 0
            && (opcode == EXPR_TEST_VALUE
             || *(unsigned char *)(snapshot_node.high_word_or_right + 10) == 8
             && (*(unsigned short *)(snapshot_node.high_word_or_right + 8) & 8) == 0) )
          {
            if ( opcode == EXPR_TEST_VALUE )
            {
              folded_operand = make_logical_not((SdsExpression *)snapshot_node.value_or_left);
              rewritten_operand = make_logical_not(folded_operand);
            }
            else
            {
              rewritten_operand = make_comparison_expression(
                                   (int)snapshot_node.third_or_mode >> 8,
                                   (SdsExpression *)snapshot_node.value_or_left,
                                   (SdsExpression *)snapshot_node.high_word_or_right);
            }
            node_or_type_view = &node->type_header;
            opcode = 8;
            node->opcode = EXPR_CONSTANT;
            BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)rewritten_operand->value_or_left;
          }
          if ( opcode == EXPR_EXTEND_IN_PLACE
            && types_compatible(
                 (SdsTypeHeader *)&snapshot_node,
                 (SdsTypeHeader *)snapshot_node.value_or_left) )
          {
            node_or_type_view = &node->type_header;
            backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)snapshot_node.value_or_left);
            backend_copy_header8(node_or_type_view, &snapshot_node);
          }
          else if ( opcode != EXPR_CONSTANT )
          {
            if ( (opcode == EXPR_ADD_ASSIGN || opcode == EXPR_MULTIPLY_ASSIGN || opcode == EXPR_AND_ASSIGN || opcode == EXPR_OR_ASSIGN || opcode == EXPR_XOR_ASSIGN)
              && *(unsigned char *)(snapshot_node.value_or_left + 10) == 19
              && (*(unsigned short *)(snapshot_node.value_or_left + 8) & 1) != 0
              && *(unsigned char *)(snapshot_node.high_word_or_right + 10) == 10
              && (backend_register_masks[*(unsigned int *)(snapshot_node.high_word_or_right + 28)]
                & backend_blocked_register_mask) == 0 )
            {
              node->value_or_left = snapshot_node.high_word_or_right;
              node->high_word_or_right = snapshot_node.value_or_left;
              backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              if ( track_node_context )
                find_reused_register(snapshot_node.value_or_left, 0, 0, (char)snapshot_node.opcode, 1);
              saved_context.byte_count = pending_stack_pop_bytes;
              saved_context.region_begin = stack_pop_region_begin;
              saved_context.region_end = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            else if ( selection_flags )
            {
              if ( opcode != EXPR_ASSIGN )
                ccm_template_error(str_crunch_notcrunched);
              if ( track_node_context )
                find_reused_register(snapshot_node.high_word_or_right, request_flags & 0x10, 0, (char)snapshot_node.opcode, 0);
              if ( *(unsigned char *)(snapshot_node.value_or_left + 10) == 19 && track_node_context )
                find_reused_register(snapshot_node.value_or_left, 1, 0, (char)snapshot_node.opcode, 1);
            }
            if ( opcode != EXPR_PUSH_ARGUMENT || (snapshot_node.flags & 0x40) == 0 )
            {
              saved_parent_mode = ccm_drop_left_fragment;
              ccm_drop_left_fragment = context_opcode == EXPR_VOID;
              backend_match_parent_rule_list(backend_parent_rules_by_opcode[opcode], node, rule, selection_flags | class_size_or_flags);
              ccm_drop_left_fragment = saved_parent_mode;
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_context.byte_count;
              stack_pop_region_begin = saved_context.region_begin;
              stack_pop_region_end = saved_context.region_end;
            }
          }
        }
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
        break;
      }
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_COMPARISON) != 0 )
      {
        auxiliary_output = 0;
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_COMPARE;
        BACKEND_THIRD_CARRIER(node_or_type_view) = (SdsDerivationEntry *)(opcode << 8);
        if ( opcode == EXPR_EQUAL || opcode == EXPR_NOT_EQUAL )
          BACKEND_THIRD_CARRIER(node_or_type_view) = (SdsDerivationEntry *)((int)BACKEND_THIRD_CARRIER(node_or_type_view) | 1);
        node_or_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
        class_size_or_flags = backend_type_class(node_or_type_view);
        if ( BACKEND_NODE_OPCODE(node_or_type_view) == 8 && (BACKEND_NODE_FLAGS(node_or_type_view) & 8) == 0 )
          ccm_header_is_integer(node_or_type_view);
        condition_carrier = (SdsDerivationEntry *)backend_lower_condition_selector(opcode, class_size_or_flags, &auxiliary_output);
        if ( auxiliary_output )
          node->flags_or_third |= 2u;
        records = backend_condition_preparation_rules();
        if ( records )
        {
          if ( !ccm_any_register_rule_free(records) )
            spill_temporary_register((int)*records);
        }
        else
        {
          backend_prepare_codegen_state();
        }
        ccm_normalize_and_lower_node(node, 0, 1, 0, context_opcode, context_operand_slot);
        node_or_type_view = &node->type_header;
        if ( !node->value_or_left )
          BACKEND_LEFT_CARRIER(node_or_type_view) = condition_carrier;
        goto refresh_node_snapshot;
      }
      if ( opcode == EXPR_LOGICAL_NOT )
      {
        if ( (request_flags & 1) == 0 )
        {
          preparation_rule_list = backend_alternate_preparation_rules();
          if ( preparation_rule_list )
          {
            if ( !ccm_any_register_rule_free(preparation_rule_list) )
              spill_temporary_register((int)*preparation_rule_list);
          }
          else
          {
            backend_prepare_codegen_state();
          }
        }
        if ( jump_pair )
        {
          if ( (snapshot_node.third_or_mode & 1) != 0 )
          {
            jump_pair_work[0] = jump_pair[1];
            jump_pair_work[1] = *jump_pair;
          }
          else
          {
            jump_pair_work[0] = *jump_pair;
            jump_pair_work[1] = jump_pair[1];
          }
          jump_work_pointer = jump_pair_work;
        }
        else
        {
          jump_work_pointer = 0;
        }
        if ( (snapshot_node.third_or_mode & 1) != 0 )
          class_size_or_flags = condition_code_map[(unsigned int)test_condition((ccm1q_expression_view *)snapshot_node.value_or_left, jump_work_pointer)];
        else
          class_size_or_flags = (unsigned int)test_condition((ccm1q_expression_view *)snapshot_node.value_or_left, jump_work_pointer);
        if ( jump_work_pointer )
        {
          if ( (snapshot_node.third_or_mode & 1) != 0 )
          {
            jump_pair[1] = jump_pair_work[0];
            *jump_pair = jump_pair_work[1];
          }
          else
          {
            jump_pair[1] = jump_pair_work[1];
            *jump_pair = jump_pair_work[0];
          }
        }
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_CONDITION_CODES;
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)class_size_or_flags;
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      else if ( opcode == EXPR_ADDRESS_OF )
      {
        operand_node = (SdsExpression *)snapshot_node.value_or_left;
        ccm_normalize_and_lower_node(
          (SdsExpression *)snapshot_node.value_or_left,
          0,
          16,
          0,
          20,
          0);
        node_or_type_view = &operand_node->type_header;
        if ( operand_node->opcode != EXPR_INDIRECTION )
        {
          backend_materialize_expression(operand_node, 0);
          node_or_type_view = &operand_node->type_header;
        }
        operand_node = (SdsExpression *)BACKEND_LEFT_CARRIER(node_or_type_view);
        node_or_type_view = &node->type_header;
        backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)operand_node);
        backend_copy_header8(node_or_type_view, &snapshot_node);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      else if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) != 0 )
      {
        if ( last_statement_symbol )
          *(unsigned int *)(last_statement_symbol + 8) |= 0x10u;
        backend_prepare_codegen_state();
        if ( opcode == EXPR_CALL_WITH_ARGUMENTS )
        {
          operand_node = (SdsExpression *)snapshot_node.value_or_left;
          ccm_normalize_and_lower_node(
            (SdsExpression *)snapshot_node.value_or_left,
            0,
            0,
            0,
            48,
            0);
          ccm_release_tree_registers((int)operand_node);
          node_or_type_view = &node->type_header;
          opcode = 31;
          node->opcode = EXPR_CALL_NO_ARGUMENTS;
          BACKEND_LEFT_CARRIER(node_or_type_view) = *(SdsDerivationEntry **)&node_or_type_view[4].kind_qualifiers;
          backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
        }
        backend_copy_header8(&source_type, (unsigned int *)snapshot_node.value_or_left);
        ccm_header_base_step(&source_type, &conversion_type);
        needs_hidden_result = 0;
        if ( !header_is_void(&conversion_type) )
        {
          return_type_class = backend_type_class(&conversion_type);
          result_rule_view = (SdsInstructionRuleView *)backend_select_result_rule(return_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            if ( opcode != EXPR_CALL_WITH_RESULT_ADDRESS )
            {
              if ( context_opcode == EXPR_ASSIGN && context_operand_slot && *(unsigned char *)(*context_operand_slot + 10) == 19 )
              {
                saved_context.byte_count = pending_stack_pop_bytes;
                saved_context.region_begin = stack_pop_region_begin;
                saved_context.region_end = stack_pop_region_end;
                backend_begin_saved_codegen_context();
                second_operand_node = backend_clone_expression_form(*(ccm1q_expression_view **)(*context_operand_slot + 28), 0);
                backend_end_saved_codegen_context();
                pending_stack_pop_bytes = saved_context.byte_count;
                stack_pop_region_begin = saved_context.region_begin;
                stack_pop_region_end = saved_context.region_end;
              }
              else
              {
                ccm_template_error(str_bad_non_register_return);
              }
              node_or_type_view = &node->type_header;
              opcode = 59;
              node->opcode = EXPR_CALL_WITH_RESULT_ADDRESS;
              needs_hidden_result = 1;
              BACKEND_RIGHT_WORD(node_or_type_view) = second_operand_node;
              backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
            }
          }
        }
        third_or_mode_word = snapshot_node.third_or_mode;
        operand_node = (SdsExpression *)snapshot_node.value_or_left;
        saved_context.byte_count = pending_stack_pop_bytes;
        saved_context.region_begin = stack_pop_region_begin;
        saved_context.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        ccm_normalize_and_lower_node(
          operand_node,
          0,
          0,
          0,
          needs_hidden_result == 0 ? 0 : 0x3B,
          needs_hidden_result == 0 ? 0 : (int *)&operand_node);
        backend_match_parent_rule_list(backend_parent_rules_by_opcode[opcode], node, 0, 0);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.byte_count;
        stack_pop_region_begin = saved_context.region_begin;
        stack_pop_region_end = saved_context.region_end;
        ccm_release_tree_registers((int)operand_node);
        scratch_registers_used |= scratch_registers;
        ccm_note_call_clobbers();
        invalidate_memory_class(char_type_class);
        node_or_type_view = &node->type_header;
        if ( context_opcode == EXPR_VOID || header_is_void(node_or_type_view) )
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 4;
        }
        else if ( requires_nonregister_path )
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 19;
          BACKEND_NODE_FLAGS(node_or_type_view) = 0;
          if ( context_opcode == EXPR_ASSIGN && context_operand_slot && *(unsigned char *)(*context_operand_slot + 10) == 19 )
            operand_node = backend_clone_expression_form(*(ccm1q_expression_view **)(*context_operand_slot + 28), 0);
          else
            ccm_template_error(str_bad_non_register_return_value);
          node_or_type_view = &node->type_header;
          node->value_or_left = (unsigned int)operand_node;
        }
        else
        {
          BACKEND_NODE_OPCODE(node_or_type_view) = 10;
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)result_rule_view->opcode_dependent_aux;
          backend_prepare_register_rule((SdsInstructionRule *)result_rule_view, 0);
        }
        function_descriptor_word = ccm_function_descriptor(&source_type);
        if ( !function_descriptor_word )
          ccm_template_error(str_crunch_no_barg);
        if ( (*(unsigned char *)(function_descriptor_word + 4) & 2) != 0 )
        {
          if ( ccm_internal_stack_adjustment )
          {
            format_number(stack_offset_text, third_or_mode_word, 0);
            lib_fprintf(asm_output, str_stk, stack_offset_text);
          }
        }
        else
        {
          emit_stack_pop(third_or_mode_word);
        }
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
      }
      else if ( opcode == EXPR_COMMA || opcode == EXPR_COMMA_KEEP_OPERANDS )
      {
        operand_node = (SdsExpression *)snapshot_node.value_or_left;
        ccm_normalize_and_lower_node(
          (SdsExpression *)snapshot_node.value_or_left,
          0,
          0,
          0,
          context_opcode,
          context_operand_slot);
        ccm_release_tree_registers((int)operand_node);
        node_or_type_view = &node->type_header;
        if ( opcode != EXPR_COMMA_KEEP_OPERANDS )
          backend_copy_header8(&conversion_type, node_or_type_view);
        third_arm_type_view = BACKEND_RIGHT_TYPE_VIEW(node_or_type_view);
        backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)third_arm_type_view);
        if ( opcode != EXPR_COMMA_KEEP_OPERANDS )
          backend_copy_header8(node_or_type_view, &conversion_type);
refresh_node_snapshot:
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      else
      {
        if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        {
          if ( compiler_options.warn_on_eqmark && ccm_header_is_integer(&node->type_header) )
            ccm_pragma_warning(str_eqmark_found_in_tree);
          goto lower_conditional_node;
        }
        ccm1q_table_failure(str_crunch, opcode);
      }
    }
    opcode = (char)snapshot_node.opcode;
    if ( (request_flags & 1) != 0 && opcode != EXPR_CONDITION_CODES )
    {
      if ( snapshot_node.opcode != EXPR_CONSTANT || (snapshot_node.flags & 8) != 0 )
      {
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_TEST_VALUE;
        snapshot_copy_node = backend_copy_expression_node(&snapshot_node);
        BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)snapshot_copy_node;
        backend_copy_header8(node_or_type_view, int_type_header);
        ccm_normalize_and_lower_node(node, 0, 1, 0, context_opcode, context_operand_slot);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node);
      }
      else
      {
        constant_condition((int)node, condition_probe);
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_CONDITION_CODES;
        if ( condition_probe[0] )
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)branch_always_code;
        else
          BACKEND_LEFT_CARRIER(node_or_type_view) = (SdsDerivationEntry *)condition_never_code;
        backend_copy_header8(node_or_type_view, int_type_header);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      goto restore_policy_and_return;
    }
    if ( (request_flags & 1) != 0 || opcode != EXPR_CONDITION_CODES )
      break;
    ccm_condition_text = (int)branch_condition_names[snapshot_node.value_or_left];
    condition_rules = condition_rule_list(snapshot_node.value_or_left);
    rewritten_operand = backend_copy_expression_node(&snapshot_node);
    rewritten_operand = ccm_make_register_load(rewritten_operand, 0xFFFFFFFF);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
    rewritten_operand = (SdsExpression *)snapshot_node.value_or_left;
    backend_match_operand_rule_list(
      condition_rules,
      (SdsExpression *)snapshot_node.value_or_left,
      ccm_busy_register_mask,
      -1,
      0);
    if ( backend_pending_node_bits && *(unsigned char *)(backend_pending_rule_bits + 5) == 10 )
    {
      result_rule_view = (SdsInstructionRuleView *)backend_pending_rule_bits;
      load((SdsInstructionRule *)backend_pending_rule_bits, (SdsExpression *)backend_pending_node_bits, 64);
      if ( !backend_match_operand_rule_list(condition_rules, rewritten_operand, 0, -1, 0) )
        ccm_template_error(str_crunch_3);
      backend_invalidate_register_mask(backend_register_masks[result_rule_view->opcode_dependent_aux]);
      rputs(backend_operand_text, asm_output);
      node_or_type_view = &node->type_header;
      backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
      backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      goto restore_policy_and_return;
    }
    node_or_type_view = (SdsTypeHeader *)snapshot_node.high_word_or_right;
    rewritten_operand = backend_copy_expression_node((const void *)snapshot_node.high_word_or_right);
    opcode = 96;
    zero_value_node = make_int_constant(0);
    typed_zero_value_node = backend_convert_expression_type(zero_value_node, (SdsTypeHeader *)&snapshot_node);
    one_value_node = make_int_constant(1u);
    typed_one_value_node = backend_convert_expression_type(one_value_node, (SdsTypeHeader *)&snapshot_node);
    rewritten_operand = make_ternary_node(
                         opcode,
                         (unsigned int)rewritten_operand,
                         (unsigned int)typed_one_value_node,
                         (unsigned int)typed_zero_value_node,
                         &snapshot_node);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
lower_conditional_node:
    /* The original three operand slots drive this conditional route. */
    operand_node = (SdsExpression *)snapshot_node.value_or_left;
    second_operand_node = (SdsExpression *)snapshot_node.high_word_or_right;
    third_arm_type_view = (SdsTypeHeader *)snapshot_node.third_or_mode;
    if ( (request_flags & 1) != 0 )
    {
      third_arm_carrier = -1;
      second_arm_carrier = (SdsDerivationEntry *)-1;
      if ( second_operand_node->opcode == EXPR_CONSTANT && (second_operand_node->flags & 8) == 0 )
        second_arm_carrier = test_condition((ccm1q_expression_view *)second_operand_node, 0);
      if ( BACKEND_NODE_OPCODE(third_arm_type_view) == 8 && (BACKEND_NODE_FLAGS(third_arm_type_view) & 8) == 0 )
        third_arm_carrier = (int)test_condition((ccm1q_expression_view *)third_arm_type_view, 0);
      if ( second_arm_carrier == (SdsDerivationEntry *)-1 || third_arm_carrier == -1 )
      {
        if ( jump_pair )
        {
          if ( second_arm_carrier == (SdsDerivationEntry *)-1 )
          {
            branch_label = ccm_new_internal_name_id();
            branch_label_argument1 = branch_label;
            inverted_condition_opaque1 = negate_in_place(operand_node);
            jump_on_condition((int)inverted_condition_opaque1, branch_label_argument1, str_empty_inverted_jump);
            saved_context.byte_count = pending_stack_pop_bytes;
            saved_context.region_begin = stack_pop_region_begin;
            saved_context.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            first_jump_label = jump_pair_first_label((int)jump_pair);
            jump_on_condition((int)second_operand_node, first_jump_label, str_empty_second_operand_jump);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.byte_count;
            stack_pop_region_begin = saved_context.region_begin;
            stack_pop_region_end = saved_context.region_end;
            second_jump_label = jump_pair_second_label((int)jump_pair);
            clear_and_jump(branch_always_code, second_jump_label, str_empty_always_jump);
            emit_label_symbol(branch_label, 8);
            saved_context.byte_count = pending_stack_pop_bytes;
            saved_context.region_begin = stack_pop_region_begin;
            saved_context.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_carrier = test_condition((ccm1q_expression_view *)third_arm_type_view, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.byte_count;
            stack_pop_region_begin = saved_context.region_begin;
            stack_pop_region_end = saved_context.region_end;
            node_or_type_view = &node->type_header;
            node->opcode = EXPR_CONDITION_CODES;
            BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
            backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          }
          else
          {
            if ( (SdsDerivationEntry *)branch_always_code == second_arm_carrier )
              selected_jump_label = jump_pair_first_label((int)jump_pair);
            else
              selected_jump_label = jump_pair_second_label((int)jump_pair);
            jump_on_condition((int)operand_node, selected_jump_label, str_empty_selected_jump);
            saved_context.byte_count = pending_stack_pop_bytes;
            saved_context.region_begin = stack_pop_region_begin;
            saved_context.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_carrier = test_condition((ccm1q_expression_view *)third_arm_type_view, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_context.byte_count;
            stack_pop_region_begin = saved_context.region_begin;
            stack_pop_region_end = saved_context.region_end;
            node_or_type_view = &node->type_header;
            node->opcode = EXPR_CONDITION_CODES;
            BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
            backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
          }
        }
      }
      else
      {
        if ( (SdsDerivationEntry *)third_arm_carrier == second_arm_carrier )
        {
          operand_node = effects_of((int)operand_node);
          if ( operand_node )
          {
            node_or_type_view = &node->type_header;
            node->value_or_left = (unsigned int)operand_node;
            backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
            ccm_normalize_and_lower_node(operand_node, 0, 0, 0, 4, 0);
            ccm_release_tree_registers((int)operand_node);
          }
        }
        else if ( (SdsDerivationEntry *)branch_always_code == second_arm_carrier )
        {
          second_arm_carrier = test_condition((ccm1q_expression_view *)operand_node, jump_pair);
        }
        else
        {
          inverted_condition_node = (ccm1q_expression_view *)negate_in_place(operand_node);
          second_arm_carrier = test_condition(inverted_condition_node, jump_pair);
        }
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_CONDITION_CODES;
        BACKEND_LEFT_CARRIER(node_or_type_view) = second_arm_carrier;
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
    }
    if ( (char)snapshot_node.opcode == opcode )
    {
      branch_label = ccm_new_internal_name_id();
      branch_label_argument2 = branch_label;
      inverted_condition_opaque2 = negate_in_place(operand_node);
      jump_on_condition((int)inverted_condition_opaque2, branch_label_argument2, str_empty_inverted_jump_2);
      if ( second_operand_node )
      {
        saved_context.byte_count = pending_stack_pop_bytes;
        saved_context.region_begin = stack_pop_region_begin;
        saved_context.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != EXPR_CONDITIONAL || header_is_void(second_operand_node) )
        {
          ccm_normalize_and_lower_node(second_operand_node, 0, 0, 0, 0, 0);
        }
        else
        {
          second_arm_type_class = backend_type_class(&second_operand_node->type_header);
          result_rule_view = (SdsInstructionRuleView *)backend_select_arm_result_rule(second_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            ccm_normalize_and_lower_node(second_operand_node, 0, 0, 0, 0, 0);
            store_arm_through_rule((SdsInstructionRule *)result_rule_view, (SdsExpression *)second_operand_node);
          }
          else
          {
            ccm_normalize_and_lower_node(second_operand_node, (SdsInstructionRule *)result_rule_view, 0, 0, 0, 0);
            load((SdsInstructionRule *)result_rule_view, second_operand_node, 0);
          }
        }
        if ( third_arm_type_view )
          ccm_release_tree_registers((int)second_operand_node);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.byte_count;
        stack_pop_region_begin = saved_context.region_begin;
        stack_pop_region_end = saved_context.region_end;
      }
      false_value_node = make_int_constant(0);
      node_or_type_view = &node->type_header;
      node->high_word_or_right = (unsigned int)false_value_node;
      backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      join_label = ccm_new_internal_name_id();
      clear_and_jump(branch_always_code, join_label, str_empty_join_jump);
      emit_label_symbol(branch_label, 8);
      if ( third_arm_type_view )
      {
        saved_context.byte_count = pending_stack_pop_bytes;
        saved_context.region_begin = stack_pop_region_begin;
        saved_context.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != EXPR_CONDITIONAL || header_is_void(third_arm_type_view) )
        {
          ccm_normalize_and_lower_node((SdsExpression *)third_arm_type_view, 0, 0, 0, 0, 0);
        }
        else
        {
          third_arm_type_class = backend_type_class(third_arm_type_view);
          result_rule_view = (SdsInstructionRuleView *)backend_select_arm_result_rule(third_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            ccm_normalize_and_lower_node((SdsExpression *)third_arm_type_view, 0, 0, 0, 0, 0);
            store_arm_through_rule((SdsInstructionRule *)result_rule_view, (SdsExpression *)third_arm_type_view);
          }
          else
          {
            ccm_normalize_and_lower_node(
              (SdsExpression *)third_arm_type_view,
              (SdsInstructionRule *)result_rule_view,
              0,
              0,
              0,
              0);
            load((SdsInstructionRule *)result_rule_view, (SdsExpression *)third_arm_type_view, 0);
          }
        }
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_context.byte_count;
        stack_pop_region_begin = saved_context.region_begin;
        stack_pop_region_end = saved_context.region_end;
      }
      if ( opcode == EXPR_CONDITIONAL )
      {
        node_or_type_view = &node->type_header;
        if ( !third_arm_type_view )
          third_arm_type_view = &second_operand_node->type_header;
        backend_copy_node48((ccm1q_expression_view *)node_or_type_view, (ccm1q_expression_view *)third_arm_type_view);
        backend_copy_header8(node_or_type_view, &snapshot_node);
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      else
      {
        if ( third_arm_type_view || second_operand_node )
        {
          if ( third_arm_type_view )
            ccm_release_tree_registers((int)third_arm_type_view);
          else
            ccm_release_tree_registers((int)second_operand_node);
        }
        node_or_type_view = &node->type_header;
        node->opcode = EXPR_VOID;
        backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
      }
      emit_label_symbol(join_label, 8);
    }
  }
  if ( snapshot_node.opcode == EXPR_CONSTANT
    && (snapshot_node.flags & 8) == 0
    && literal_fold_mode
    && (literal_fold_mode == 1 || context_opcode != EXPR_VOID && context_opcode != EXPR_ASSIGN)
    && ccm_header_is_floating(&snapshot_node) )
  {
    snapshot_node.type_header.kind_qualifiers |= CCM1Q_TYPE_CONST;
    literal_derivation_carrier = (SdsDerivationEntry *)float_constant_label(
                                           (SdsTypeHeader *)&snapshot_node,
                                           &snapshot_node.value_or_left);
    rewritten_operand = make_symbol_value(literal_derivation_carrier, (SdsTypeHeader *)&snapshot_node, 0);
    node_or_type_view = &node->type_header;
    backend_copy_node48((ccm1q_expression_view *)node, (ccm1q_expression_view *)rewritten_operand);
    backend_copy_node48(&snapshot_node, (ccm1q_expression_view *)node_or_type_view);
  }
restore_policy_and_return:
  result = compiler_options.select_volatile_instruction_rules;
  if ( compiler_options.select_volatile_instruction_rules )
  {
    result = restore_policy_on_exit;
    if ( restore_policy_on_exit )
      return set_rule_mode(0);
  }
  return result;
}
