/* Select operand forms and registers for the expression tree. */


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
#include "m68k_conditions.h"
#include "symbol_kinds.h"

int lib_printf(const char *const Format, ...);
extern char str_crunch_en[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_wantpl_0x_flags_0x_jump[];
int dump_expression_node(int);
extern SdsTypeHeader *codegen_expression_root;
int poll_break(void);
extern int poll_break_counter;
int backend_type_size_bytes(SdsTypeHeader *type);
int integer_class_of_size(int object_size);
SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int int_type_header[2];
int backend_type_class(SdsTypeHeader *type);
void crunch_node_operands(SdsExpression *node);
extern char backend_normalized_opcodes[];
int register_class_conversion(int first_type_class, int second_type_class, int ignored_register_id);
int binary_float_conversion(int opcode, int left_type_class, int right_type_class);
int unary_conversion_none(int ignored_opcode, int ignored_type_class);
int tmpreg(SdsInstructionRule *record, int allow_busy_special);
int ccm_is_address_register_id(int operand_register_id);
int simple_address_operand(SdsExpression *node);
int ccm_is_temporary_register_node(int);
extern short register_type_class_masks[];
extern char split_constant_compound_assignments;
int unary_float_conversion(int opcode, int type_class);
int operand_reusable(int);
int rule_register_supports(int, char);
int inst(SdsInstructionRule **records, SdsExpression *node, SdsInstructionRule *wanted_record, unsigned int class_size_or_flags);
int ccm_qualifier_test(SdsTypeHeader *snapshot_node, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int pending_stack_pop_bytes;
extern int stack_pop_region_begin;
extern int stack_pop_region_end;
void backend_begin_saved_codegen_context(void);
void backend_end_saved_codegen_context(void);
SdsExpression *make_comparison_expression(int, SdsExpression *, SdsExpression *node);
extern unsigned int register_masks[24];
extern int registers_taken;
extern char str_crunch_notcrunched[];
extern char ccm_drop_left_fragment;
int types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
int backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output);
SdsInstructionRule **backend_condition_preparation_rules(void);
int spill_temporary_register(int);
int ccm_any_register_rule_free(SdsInstructionRule **records);
void ccm_spill_all_temporaries(void);
SdsInstructionRule **backend_alternate_preparation_rules(void);
extern int condition_code_map[];
void backend_materialize_expression(SdsExpression *node, int mode);
extern SdsSymbol *last_statement_symbol;
void ccm_release_tree_registers(int);
void ccm_header_base_step(SdsTypeHeader *source_type, SdsTypeHeader *conversion_type);
extern char str_bad_non_register_return[];
extern unsigned int scratch_registers_used;
extern unsigned int scratch_registers;
int ccm_note_call_clobbers(void);
int invalidate_memory_class(int write_type_class);
extern unsigned int char_type_class;
extern char str_bad_non_register_return_value[];
unsigned int ccm_function_descriptor(SdsTypeHeader *type);
extern char str_crunch_no_barg[];
char *format_number(char *stack_offset_text, unsigned int, int);
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_stk[];
extern unsigned int ccm_internal_stack_adjustment;
void emit_stack_pop(int);
char ccm_pragma_warning(char *Source);
extern char str_eqmark_found_in_tree[];
int ccm1q_table_failure(char *Format, int);
extern char str_crunch[];
extern int branch_always_code;
extern int condition_never_code;
extern char *branch_condition_names[];
SdsInstructionRule **condition_rule_list(int type_class);
int backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int class_size_or_flags);
extern unsigned int ccm_busy_register_mask;
int load(SdsInstructionRule *rule, SdsExpression *node, int);
extern char str_crunch_3[];
void backend_invalidate_register_mask(unsigned int invalidated_mask);
int rputs(const char *, FILE *File);
extern char *backend_operand_text;
SdsExpression *make_int_constant(unsigned int);
int ccm_new_internal_name_id(void);
void *negate_in_place(void *);
void jump_on_condition(int, int, char *Source);
extern char str_empty_inverted_jump[4];
int jump_pair_first_label(int);
extern char str_empty_second_operand_jump[4];
int jump_pair_second_label(unsigned int labels[2]);
void clear_and_jump(int, int, char *Source);
extern char str_empty_always_jump[4];
int emit_label_symbol(int, int);
extern char str_empty_selected_jump[4];
SdsExpression *effects_of(int);
extern char str_empty_inverted_jump_2[4];
SdsInstructionRule *backend_select_arm_result_rule(int type_class, int *requires_nonregister_path);
int store_arm_through_rule(SdsInstructionRule *rule, SdsExpression *arm);
extern char str_empty_join_jump[4];
SdsSymbol *float_constant_label(SdsTypeHeader *snapshot_node, unsigned int *);
int make_symbol_value(int symbol, int reference_type, int reference_offset);
extern char literal_fold_mode;

enum {
  COMPARE_EQUALITY_TEST = 1,
  COMPARE_REGISTER_OPERAND = 2,
  COMPARE_OPCODE_SHIFT = 8,
  NEGATE_CONDITION_RESULT = 1
};

int crunch(SdsExpression *node, SdsInstructionRule *rule, int request_flags,
           int *jump_pair, int context_opcode, SdsExpression *const *context_operand_slot)
{
  SdsExpression *copied_operand;
  int queried_type_class_1;
  int queried_type_class_2;
  int queried_type_class_3;
  int queried_type_class_4;
  SdsExpression *folded_operand;
  int return_type_class;
  SdsExpression *inverted_condition_node;
  int first_jump_label;
  int second_jump_label;
  int second_arm_type_class;
  int third_arm_type_class;
  SdsExpression *snapshot_copy_node;
  SdsExpression *zero_value_node;
  SdsExpression *one_value_node;
  SdsExpression *typed_one_value_node;
  int result;
  SdsExpression *typed_zero_value_node;
  int selected_jump_label;
  int can_swap_operands;
  SdsSymbol *literal_symbol;
  unsigned char condition_probe;
  int third_arm_condition;
  int second_arm_condition;
  char stack_offset_text[12];
  SdsFunctionDescriptor *descriptor;
  char needs_hidden_result;
  SdsInstructionRule **preparation_rule_list;
  int *jump_work_pointer;
  int jump_pair_work[2];
  SdsInstructionRule **records;
  int auxiliary_output;
  int condition_code;
  char saved_parent_mode;
  int keep_assignment_node;
  SdsInstructionRule *rhs_wanted_rule;
  SdsInstructionRule *lhs_wanted_rule;
  SdsInstructionRule *prepared_child_rule;
  SdsExpression *temporary_assignment_node;
  int constant_bit_mask;
  SdsExpression *nested_constant;
  SdsExpression *nested_operand;
  SdsExpression *comparison_constant;
  SdsExpression *other_operand;
  int children_prepared;
  int use_rhs_rule_list;
  SdsExpression *false_value_node;
  int right_type_class;
  int argument_stack_bytes;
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
  struct {
    int byte_count;
    int region_begin;
    int region_end;
  } saved_stack;
  char restore_policy_on_exit;
  SdsExpression *work_node;
  int requires_nonregister_path;
  SdsTypeHeader source_type;
  int replacement_opcode;
  unsigned short allowed_register_mask;
  SdsExpression *third_arm;
  int join_label;
  SdsInstructionRule *result_rule;
  int opcode;
  SdsExpression *rewritten_operand;
  SdsExpression *second_operand_node;
  int branch_label;
  int operand_register_id;
  SdsExpression snapshot_node;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_crunch_en);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_wantpl_0x_flags_0x_jump, rule, request_flags, jump_pair, context_opcode, context_operand_slot);
    dump_expression_node((int)codegen_expression_root);
  }
  if ( compiler_options.select_volatile_instruction_rules )
  {
    if ( get_instruction_rule_mode() || !reads_volatile(node) )
    {
      restore_policy_on_exit = 0;
    }
    else
    {
      restore_policy_on_exit = 1;
      set_instruction_rule_mode(1);
    }
  }
  track_node_context = context_opcode != EXPR_CALL_WITH_RESULT_ADDRESS || !context_operand_slot || *context_operand_slot != node;
  if ( track_node_context )
  {
    if ( context_operand_slot )
      find_reused_register(node, request_flags & 0x10, SDS_REUSE_USE_REGISTER, context_opcode, *context_operand_slot == node);
    else
      find_reused_register(node, request_flags & 0x10, SDS_REUSE_USE_REGISTER, context_opcode, 0);
  }
  copy_expression_record(&snapshot_node, node);
  /* Refresh the node snapshot after each in-place rewrite. */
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
        && snapshot_node.left_operand->opcode == EXPR_NEGATE
        && snapshot_node.right_operand->opcode != EXPR_NEGATE )
      {
        work_node = node;
        node->left_operand = snapshot_node.right_operand;
        work_node->right_operand = snapshot_node.left_operand;
        copy_expression_record(&snapshot_node, work_node);
      }
      if ( (request_flags & 1) != 0 && opcode == EXPR_BITWISE_AND )
      {
        while ( 1 )
        {
          work_node = snapshot_node.left_operand;
          other_operand = snapshot_node.right_operand;
          if ( snapshot_node.left_operand->opcode != EXPR_CONSTANT
            || (work_node->flags & EXPR_STACK_OFFSET) != 0 )
          {
            if ( other_operand->opcode != EXPR_CONSTANT || (other_operand->flags & EXPR_STACK_OFFSET) != 0 )
              break;
            SdsExpression *original_left = work_node;
            work_node = other_operand;
            other_operand = original_left;
          }
          class_size_or_flags = backend_type_size_bytes(&snapshot_node.type_header);
          if ( (int)class_size_or_flags < 2
            || ((-1 << (4 * class_size_or_flags)) & (int)work_node->constant_word) != 0
            || get_instruction_rule_mode()
            && other_operand->opcode != EXPR_REGISTER
            && (other_operand->opcode != EXPR_CONVERT || other_operand->left_operand->opcode != EXPR_REGISTER) )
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
          work_node = node;
          copy_expression_record(node, rewritten_operand);
          copy_expression_record(&snapshot_node, work_node);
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
          work_node = snapshot_node.left_operand;
          comparison_constant = snapshot_node.right_operand;
          if ( snapshot_node.left_operand->opcode != EXPR_BITWISE_AND )
          {
            SdsExpression *original_left = work_node;
            work_node = comparison_constant;
            comparison_constant = original_left;
          }
          if ( work_node->opcode != EXPR_BITWISE_AND
            || comparison_constant->opcode != EXPR_CONSTANT
            || (comparison_constant->flags & EXPR_STACK_OFFSET) != 0 )
          {
            break;
          }
          nested_constant = work_node->left_operand;
          nested_operand = work_node->right_operand;
          if ( nested_constant->opcode != EXPR_CONSTANT || (nested_constant->flags & EXPR_STACK_OFFSET) != 0 )
          {
            if ( nested_operand->opcode != EXPR_CONSTANT || (nested_operand->flags & EXPR_STACK_OFFSET) != 0 )
              break;
            SdsExpression *swap = nested_constant;
            nested_constant = nested_operand;
            nested_operand = swap;
          }
          class_size_or_flags = backend_type_size_bytes(&snapshot_node.type_header);
          if ( (int)class_size_or_flags < 2 )
            break;
          constant_bit_mask = -1 << (4 * class_size_or_flags);
          if ( (comparison_constant->constant_word & constant_bit_mask) != 0
            || (nested_constant->constant_word & constant_bit_mask) != 0
            || get_instruction_rule_mode()
            && nested_operand->opcode != EXPR_REGISTER
            && (nested_operand->opcode != EXPR_CONVERT || nested_operand->left_operand->opcode != EXPR_REGISTER) )
          {
            break;
          }
          conversion_type.derivation_count = 0;
          conversion_type.kind_qualifiers = integer_class_of_size((int)class_size_or_flags >> 1);
          if ( !conversion_type.kind_qualifiers )
            break;
          conversion_type.kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
          snapshot_node.left_operand = backend_convert_expression_type(
                                                      snapshot_node.left_operand,
                                                      &conversion_type);
          snapshot_node.right_operand = backend_convert_expression_type(
                                                      snapshot_node.right_operand,
                                                      &conversion_type);
          copy_type_header(&snapshot_node.type_header, &conversion_type);
          copy_expression_record(node, &snapshot_node);
        }
      }
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 || opcode == EXPR_INDIRECTION )
        break;
      if ( (request_flags & 1) != 0 && (request_flags & 8) == 0 )
      {
        if ( opcode == EXPR_BITWISE_AND && backend_parent_rules_by_opcode[EXPR_TEST_BIT] )
        {
          work_node = node;
          opcode = EXPR_TEST_BIT;
          node->opcode = EXPR_TEST_BIT;
          copy_expression_record(&snapshot_node, work_node);
        }
        else if ( opcode == EXPR_ADD )
        {
          work_node = snapshot_node.right_operand;
          if ( snapshot_node.right_operand->opcode == EXPR_NEGATE )
          {
            copy_type_header(&conversion_type, &work_node->type_header);
            copy_expression_record(work_node, work_node->left_operand);
            copy_type_header(&work_node->type_header, &conversion_type);
            work_node = node;
            opcode = EXPR_NOT_EQUAL;
            node->opcode = EXPR_NOT_EQUAL;
            copy_type_header(&work_node->type_header, int_type_header);
            copy_expression_record(&snapshot_node, work_node);
          }
        }
      }
      class_size_or_flags = backend_type_class(&snapshot_node.type_header);
      work_node = snapshot_node.left_operand;
      first_type_class = backend_type_class(&snapshot_node.left_operand->type_header);
      if ( work_node->opcode == EXPR_REGISTER )
        operand_register_id = (int)work_node->register_id;
      else
        operand_register_id = -1;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
        right_type_class = backend_type_class(&snapshot_node.right_operand->type_header);
      if ( backend_normalized_opcodes[opcode]
        && (opcode == EXPR_CONVERT && register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
         || (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 && binary_float_conversion(opcode, first_type_class, right_type_class)
         || (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 && unary_conversion_none(opcode, first_type_class)) )
      {
        crunch_node_operands(node);
        use_rhs_rule_list = 1;
        children_prepared = 1;
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = make_register_load(rewritten_operand, 0xFFFFFFFF);
        work_node = node;
        copy_expression_record(node, rewritten_operand);
        copy_expression_record(&snapshot_node, work_node);
        opcode = EXPR_ASSIGN;
      }
      if ( rule && rule->node_opcode == EXPR_REGISTER && ccm_is_address_register_id(rule->opcode_dependent_aux) && simple_address_operand(node) )
      {
        tmpreg(rule, 0);
        rewritten_operand = backend_copy_expression_node(node);
        rewritten_operand = make_register_load(rewritten_operand, rule->opcode_dependent_aux);
        copy_expression_record(node, rewritten_operand);
        crunch(node, rule, request_flags, 0, context_opcode, context_operand_slot);
        copy_expression_record(&snapshot_node, node);
        break;
      }
      if ( backend_normalized_opcodes[opcode] || opcode == EXPR_COMPARE && (snapshot_node.comparison_options & COMPARE_REGISTER_OPERAND) != 0 )
      {
        if ( ccm_is_address_register_id(-1) )
        {
          if ( simple_address_operand(node) )
          {
            if ( context_opcode == EXPR_ASSIGN )
            {
              if ( context_operand_slot )
              {
                work_node = *context_operand_slot;
                if ( work_node->opcode == EXPR_REGISTER )
                {
                  if ( ccm_is_address_register_id((int)work_node->register_id) )
                  {
                    copy_type_header(&conversion_type, &work_node->type_header);
                    copied_operand = backend_copy_expression_node(work_node);
                    temporary_assignment_node = make_binary_node(EXPR_ASSIGN, copied_operand, node, &conversion_type);
                    crunch(temporary_assignment_node, 0, request_flags, 0, 51, context_operand_slot);
                    copy_expression_record(node, temporary_assignment_node);
                    copy_expression_record(&snapshot_node, node);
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
        if ( backend_normalized_opcodes[opcode] || opcode == EXPR_COMPARE && (snapshot_node.comparison_options & COMPARE_REGISTER_OPERAND) != 0 )
        {
          if ( opcode == EXPR_ADD || opcode == EXPR_MULTIPLY || opcode == EXPR_BITWISE_AND || opcode == EXPR_BITWISE_XOR || opcode == EXPR_BITWISE_OR )
          {
            other_opcode = (signed char)snapshot_node.right_operand->opcode;
            if ( other_opcode != EXPR_REGISTER && other_opcode != EXPR_NEGATE && other_opcode != EXPR_CONSTANT )
            {
              if ( snapshot_node.left_operand->opcode == EXPR_REGISTER
                || (!track_node_context
                  ? (can_swap_operands = 0)
                  : (can_swap_operands = find_reused_register(snapshot_node.left_operand, request_flags & 0x10, SDS_REUSE_CHECK_REGISTER, (char)snapshot_node.opcode, 1) != -1),
                    can_swap_operands) )
              {
                work_node = node;
                node->left_operand = snapshot_node.right_operand;
                work_node->right_operand = snapshot_node.left_operand;
                copy_expression_record(&snapshot_node, work_node);
              }
            }
          }
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
          {
            class_size_or_flags = (signed char)snapshot_node.left_operand->opcode;
            if ( class_size_or_flags == 8 || class_size_or_flags == 12 )
            {
              crunch(
                snapshot_node.right_operand,
                0,
                0,
                0,
                (char)snapshot_node.opcode,
                &snapshot_node.left_operand);
              if ( track_node_context )
                find_reused_register(snapshot_node.left_operand, request_flags & 0x10, SDS_REUSE_USE_REGISTER, (char)snapshot_node.opcode, 1);
              children_prepared = 1;
            }
          }
          if ( ccm_is_temporary_register_node((int)snapshot_node.left_operand) )
          {
            rewritten_operand = snapshot_node.left_operand;
          }
          else if ( (opcode == EXPR_ADD || opcode == EXPR_BITWISE_AND || opcode == EXPR_BITWISE_OR || opcode == EXPR_BITWISE_XOR)
                 && ccm_is_temporary_register_node((int)snapshot_node.right_operand) )
          {
            rewritten_operand = snapshot_node.right_operand;
            node->right_operand = snapshot_node.left_operand;
          }
          else
          {
            rewritten_operand = make_register_load(snapshot_node.left_operand, 0xFFFFFFFF);
          }
          if ( opcode == EXPR_COMPARE )
            opcode = EXPR_COMPARE_REGISTER;
          else
            opcode = backend_normalized_opcodes[opcode];
          work_node = node;
          node->opcode = opcode;
          work_node->flags = 0;
          work_node->left_operand = rewritten_operand;
          copy_expression_record(&snapshot_node, work_node);
          if ( children_prepared )
          {
            prepared_child_rule = rule;
            if ( !rule
              || (allowed_register_mask = backend_opcode_register_classes[opcode], !allowed_register_mask)
              || ((unsigned short)register_type_class_masks[rule->opcode_dependent_aux] & allowed_register_mask) == 0 )
            {
              prepared_child_rule = 0;
            }
            crunch(
              snapshot_node.left_operand,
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
          other_opcode = (signed char)snapshot_node.right_operand->opcode;
          if ( (backend_opcode_class_flags[other_opcode] & EXPR_CLASS_LEAF) != 0
            && snapshot_node.left_operand->opcode == EXPR_INDIRECTION
            && track_node_context
            && find_reused_register(snapshot_node.left_operand, request_flags & 0x10, SDS_REUSE_FIND_FREE_REGISTER, (char)snapshot_node.opcode, 1) != -1 )
          {
            rewritten_operand = backend_copy_expression_node(&snapshot_node);
            snapshot_node.right_operand = rewritten_operand;
            snapshot_node.opcode = EXPR_ASSIGN;
            snapshot_node.flags = 0;
            snapshot_node.left_operand = backend_clone_expression_form(
                                                        snapshot_node.left_operand,
                                                        0);
            copy_expression_record(node, &snapshot_node);
            opcode = EXPR_ASSIGN;
            if ( track_node_context )
              find_reused_register(rewritten_operand->left_operand, request_flags & 0x10, SDS_REUSE_USE_REGISTER, (char)rewritten_operand->opcode, 1);
          }
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        work_node = snapshot_node.right_operand;
        other_opcode = (signed char)snapshot_node.right_operand->opcode;
        if ( other_opcode == EXPR_NEGATE || other_opcode == EXPR_COMPLEMENT )
        {
          if ( snapshot_node.left_operand->opcode == EXPR_REGISTER
            || (queried_type_class_1 = backend_type_class(&work_node->type_header), unary_float_conversion(other_opcode, queried_type_class_1)) )
          {
            if ( backend_normalized_opcodes[other_opcode] )
            {
              second_operand_node = snapshot_node.right_operand;
              work_node = snapshot_node.right_operand;
              second_operand_node->opcode = EXPR_ASSIGN;
              work_node->right_operand = work_node->left_operand;
              copy_type_header(&work_node->type_header, &snapshot_node.type_header);
              work_node->left_operand = snapshot_node.left_operand;
              work_node = node;
              node->opcode = backend_normalized_opcodes[other_opcode];
              opcode = (signed char)work_node->opcode;
              work_node->left_operand = second_operand_node;
              copy_expression_record(&snapshot_node, work_node);
            }
          }
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        second_operand_node = snapshot_node.right_operand;
        work_node = snapshot_node.right_operand;
        if ( backend_normalized_opcodes[(signed char)snapshot_node.right_operand->opcode] )
        {
          saved_operand_predicate = header_is_bit_field(&snapshot_node);
          copy_expression_record(&snapshot_node, work_node);
          opcode = (char)snapshot_node.opcode;
          class_size_or_flags = backend_type_class(&snapshot_node.type_header);
          work_node = snapshot_node.left_operand;
          first_type_class = backend_type_class(&snapshot_node.left_operand->type_header);
          if ( work_node->opcode == EXPR_REGISTER )
            operand_register_id = (int)work_node->register_id;
          else
            operand_register_id = -1;
          if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
            right_type_class = backend_type_class(&snapshot_node.right_operand->type_header);
          if ( (opcode == EXPR_CONVERT && !saved_operand_predicate && (class_size_or_flags = register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)) != 0
             || (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0
             && (class_size_or_flags = binary_float_conversion(opcode, first_type_class, right_type_class)) != 0
             || (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 && (class_size_or_flags = unary_conversion_none(opcode, first_type_class)) != 0)
            && (class_size_or_flags == 1 || operand_reusable((int)node)) )
          {
            crunch_node_operands(second_operand_node);
            if ( track_node_context )
              find_reused_register(node->left_operand, 1, SDS_REUSE_USE_REGISTER, (char)node->opcode, 1);
            use_rhs_rule_list = 1;
            children_prepared = 1;
          }
          copy_expression_record(&snapshot_node, node);
          opcode = (char)snapshot_node.opcode;
        }
      }
      if ( opcode == EXPR_ASSIGN && !use_rhs_rule_list )
      {
        work_node = snapshot_node.left_operand;
        if ( snapshot_node.left_operand->opcode == EXPR_REGISTER )
        {
          operand_register_id = (int)work_node->register_id;
          other_opcode = (signed char)snapshot_node.right_operand->opcode;
          if ( operand_register_id != -1 && ((backend_opcode_class_flags[other_opcode] & EXPR_CLASS_BINARY) != 0 || other_opcode == EXPR_CONVERT) )
          {
            replacement_opcode = backend_normalized_opcodes[other_opcode];
            if ( replacement_opcode )
            {
              if ( ((unsigned short)backend_opcode_register_classes[replacement_opcode]
                  & (unsigned short)register_type_class_masks[operand_register_id]) != 0
                && operand_reusable((int)node)
                && (!ccm_is_address_register_id(operand_register_id) || !simple_address_operand(snapshot_node.right_operand)) )
              {
                work_node = snapshot_node.right_operand;
                second_operand_node = work_node->left_operand;
                first_type_class = backend_type_class(&second_operand_node->type_header);
                if ( other_opcode != EXPR_CONVERT )
                {
                  third_arm = work_node->right_operand;
                  right_type_class = backend_type_class(&third_arm->type_header);
                }
                operand_node = snapshot_node.left_operand;
                copy_type_header(&conversion_type, &snapshot_node.left_operand->type_header);
                class_size_or_flags = backend_type_class(&conversion_type);
                if ( other_opcode == EXPR_CONVERT
                  && !register_class_conversion(first_type_class, class_size_or_flags, operand_register_id)
                  && (queried_type_class_2 = backend_type_class(&snapshot_node.type_header), queried_type_class_2 == class_size_or_flags)
                  && (queried_type_class_3 = backend_type_class(&snapshot_node.right_operand->type_header), queried_type_class_3 == class_size_or_flags)
                  && rule_register_supports(operand_register_id, first_type_class)
                  || other_opcode != EXPR_CONVERT
                  && right_type_class == first_type_class
                  && (class_size_or_flags == first_type_class
                   || (conversion_type.kind_qualifiers ^= CCM1Q_TYPE_UNSIGNED,
                       queried_type_class_4 = backend_type_class(&conversion_type),
                       queried_type_class_4 == first_type_class))
                  && !binary_float_conversion(other_opcode, first_type_class, right_type_class) )
                {
                  copy_type_header(&conversion_type, second_operand_node);
                  copy_type_header(operand_node, &conversion_type);
                  operand_node = make_binary_node(EXPR_ASSIGN, operand_node, second_operand_node, &conversion_type);
                  work_node = node;
                  opcode = replacement_opcode;
                  node->opcode = replacement_opcode;
                  work_node->left_operand = operand_node;
                  if ( other_opcode != EXPR_CONVERT )
                    work_node->right_operand = third_arm;
                  copy_expression_record(&snapshot_node, work_node);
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
            second_operand_node = snapshot_node.right_operand;
            if ( snapshot_node.right_operand->opcode == EXPR_NEGATE )
            {
              work_node = node;
              opcode = EXPR_SUBTRACT_ASSIGN;
              node->opcode = EXPR_SUBTRACT_ASSIGN;
              copy_expression_record(&snapshot_node, work_node);
              work_node = second_operand_node;
              copy_type_header(&conversion_type, second_operand_node);
              third_arm = work_node->left_operand;
              copy_expression_record(work_node, third_arm);
              copy_type_header(&work_node->type_header, &conversion_type);
            }
          }
        }
        class_size_or_flags = request_flags & 0x51;
        if ( use_rhs_rule_list )
        {
          class_size_or_flags |= 2u;
          inst(
            backend_parent_rules_by_opcode[(signed char)snapshot_node.right_operand->opcode],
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
            && (opcode != EXPR_PUSH_ARGUMENT || (other_opcode = (signed char)snapshot_node.left_operand->opcode, (backend_opcode_class_flags[other_opcode] & EXPR_CLASS_CALL) == 0))
            && (opcode != EXPR_PUSH_ARGUMENT || (snapshot_node.flags & EXPR_ARGUMENT_CLASS_COPY) == 0)
            && (opcode != EXPR_ASSIGN || ccm_is_address_register_id(-1) && simple_address_operand(snapshot_node.right_operand)) )
          {
            if ( !children_prepared )
              selection_flags = 256;
          }
          else
          {
            if ( opcode == EXPR_ASSIGN
              && (work_node = snapshot_node.left_operand,
                  snapshot_node.left_operand->opcode == EXPR_REGISTER)
              && work_node->register_id == (unsigned int)-1 )
            {
              rhs_wanted_rule = rule;
            }
            else
            {
              rhs_wanted_rule = 0;
            }
            if ( opcode == EXPR_ASSIGN )
            {
              keep_assignment_node = !ccm_qualifier_test(&snapshot_node.type_header, 0x80u, 2u)
                 || !same_expression(snapshot_node.right_operand, snapshot_node.left_operand);
              crunch(
                snapshot_node.right_operand,
                rhs_wanted_rule,
                0,
                0,
                (char)snapshot_node.opcode,
                &snapshot_node.left_operand);
              if ( keep_assignment_node )
              {
                if ( same_expression(snapshot_node.right_operand, snapshot_node.left_operand) )
                {
                  copy_expression_record(node, snapshot_node.left_operand);
                  copy_expression_record(&snapshot_node, node);
                  break;
                }
              }
            }
            lhs_wanted_rule = rule;
            if ( !rule
              || (allowed_register_mask = backend_opcode_register_classes[opcode], !allowed_register_mask)
              || ((unsigned short)register_type_class_masks[rule->opcode_dependent_aux] & allowed_register_mask) == 0 )
            {
              lhs_wanted_rule = 0;
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              saved_stack.byte_count = pending_stack_pop_bytes;
              saved_stack.region_begin = stack_pop_region_begin;
              saved_stack.region_end = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            crunch(
              snapshot_node.left_operand,
              lhs_wanted_rule,
              !constant_fold_candidate ? 0x10 : 0,
              0,
              (char)snapshot_node.opcode,
              0);
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_stack.byte_count;
              stack_pop_region_begin = saved_stack.region_begin;
              stack_pop_region_end = saved_stack.region_end;
            }
            if ( opcode != EXPR_ASSIGN && (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) != 0 )
              crunch(
                snapshot_node.right_operand,
                rhs_wanted_rule,
                0,
                0,
                (char)snapshot_node.opcode,
                &snapshot_node.left_operand);
            if ( opcode == EXPR_ASSIGN && (!ccm_is_address_register_id(-1) || !simple_address_operand(snapshot_node.right_operand)) )
              selection_flags = 256;
          }
          if ( constant_fold_candidate
            && snapshot_node.left_operand->opcode == EXPR_CONSTANT
            && (snapshot_node.left_operand->flags & EXPR_STACK_OFFSET) == 0
            && (opcode == EXPR_TEST_VALUE
             || snapshot_node.right_operand->opcode == EXPR_CONSTANT
             && (snapshot_node.right_operand->flags & EXPR_STACK_OFFSET) == 0) )
          {
            if ( opcode == EXPR_TEST_VALUE )
            {
              folded_operand = make_logical_not(snapshot_node.left_operand);
              rewritten_operand = make_logical_not(folded_operand);
            }
            else
            {
              rewritten_operand = make_comparison_expression(
                                   (int)snapshot_node.comparison_options >> COMPARE_OPCODE_SHIFT,
                                   snapshot_node.left_operand,
                                   snapshot_node.right_operand);
            }
            work_node = node;
            opcode = EXPR_CONSTANT;
            node->opcode = EXPR_CONSTANT;
            work_node->constant_word = rewritten_operand->constant_word;
          }
          if ( opcode == EXPR_EXTEND_IN_PLACE
            && types_compatible(
                 &snapshot_node.type_header,
                 &snapshot_node.left_operand->type_header) )
          {
            work_node = node;
            copy_expression_record(node, snapshot_node.left_operand);
            copy_type_header(&work_node->type_header, &snapshot_node.type_header);
          }
          else if ( opcode != EXPR_CONSTANT )
          {
            if ( (opcode == EXPR_ADD_ASSIGN || opcode == EXPR_MULTIPLY_ASSIGN || opcode == EXPR_AND_ASSIGN || opcode == EXPR_OR_ASSIGN || opcode == EXPR_XOR_ASSIGN)
              && snapshot_node.left_operand->opcode == EXPR_INDIRECTION
              && (snapshot_node.left_operand->flags & 1u) != 0
              && snapshot_node.right_operand->opcode == EXPR_REGISTER
              && (register_masks[snapshot_node.right_operand->register_id]
                & registers_taken) == 0 )
            {
              node->left_operand = snapshot_node.right_operand;
              node->right_operand = snapshot_node.left_operand;
              copy_expression_record(&snapshot_node, node);
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              if ( track_node_context )
                find_reused_register(snapshot_node.left_operand, 0, SDS_REUSE_USE_REGISTER, (char)snapshot_node.opcode, 1);
              saved_stack.byte_count = pending_stack_pop_bytes;
              saved_stack.region_begin = stack_pop_region_begin;
              saved_stack.region_end = stack_pop_region_end;
              backend_begin_saved_codegen_context();
            }
            else if ( selection_flags )
            {
              if ( opcode != EXPR_ASSIGN )
                report_internal_error(str_crunch_notcrunched);
              if ( track_node_context )
                find_reused_register(snapshot_node.right_operand, request_flags & 0x10, SDS_REUSE_USE_REGISTER, (char)snapshot_node.opcode, 0);
              if ( snapshot_node.left_operand->opcode == EXPR_INDIRECTION && track_node_context )
                find_reused_register(snapshot_node.left_operand, 1, SDS_REUSE_USE_REGISTER, (char)snapshot_node.opcode, 1);
            }
            if ( opcode != EXPR_PUSH_ARGUMENT || (snapshot_node.flags & EXPR_ARGUMENT_CLASS_COPY) == 0 )
            {
              saved_parent_mode = ccm_drop_left_fragment;
              ccm_drop_left_fragment = context_opcode == EXPR_VOID;
              inst(backend_parent_rules_by_opcode[opcode], node, rule, selection_flags | class_size_or_flags);
              ccm_drop_left_fragment = saved_parent_mode;
            }
            if ( opcode == EXPR_PUSH_ARGUMENT )
            {
              backend_end_saved_codegen_context();
              pending_stack_pop_bytes = saved_stack.byte_count;
              stack_pop_region_begin = saved_stack.region_begin;
              stack_pop_region_end = saved_stack.region_end;
            }
          }
        }
        copy_expression_record(&snapshot_node, node);
        break;
      }
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_COMPARISON) != 0 )
      {
        auxiliary_output = 0;
        work_node = node;
        node->opcode = EXPR_COMPARE;
        work_node->comparison_options = (unsigned int)(opcode << COMPARE_OPCODE_SHIFT);
        if ( opcode == EXPR_EQUAL || opcode == EXPR_NOT_EQUAL )
          work_node->comparison_options |= COMPARE_EQUALITY_TEST;
        work_node = work_node->right_operand;
        class_size_or_flags = backend_type_class(&work_node->type_header);
        if ( work_node->opcode == EXPR_CONSTANT && (work_node->flags & EXPR_STACK_OFFSET) == 0 )
          ccm_header_is_integer(&work_node->type_header);
        condition_code = backend_lower_condition_selector(opcode, class_size_or_flags, &auxiliary_output);
        if ( auxiliary_output )
          node->comparison_options |= COMPARE_REGISTER_OPERAND;
        records = backend_condition_preparation_rules();
        if ( records )
        {
          if ( !ccm_any_register_rule_free(records) )
            spill_temporary_register((int)*records);
        }
        else
        {
          ccm_spill_all_temporaries();
        }
        crunch(node, 0, 1, 0, context_opcode, context_operand_slot);
        work_node = node;
        if ( !node->condition_code )
          work_node->condition_code = condition_code;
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
            ccm_spill_all_temporaries();
          }
        }
        if ( jump_pair )
        {
          if ( (snapshot_node.logical_not_options & NEGATE_CONDITION_RESULT) != 0 )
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
        if ( (snapshot_node.logical_not_options & NEGATE_CONDITION_RESULT) != 0 )
          class_size_or_flags = condition_code_map[(unsigned int)test_condition(snapshot_node.left_operand, jump_work_pointer)];
        else
          class_size_or_flags = (unsigned int)test_condition(snapshot_node.left_operand, jump_work_pointer);
        if ( jump_work_pointer )
        {
          if ( (snapshot_node.logical_not_options & NEGATE_CONDITION_RESULT) != 0 )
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
        work_node = node;
        node->opcode = EXPR_CONDITION_CODES;
        work_node->condition_code = (unsigned int)class_size_or_flags;
        copy_expression_record(&snapshot_node, work_node);
      }
      else if ( opcode == EXPR_ADDRESS_OF )
      {
        operand_node = snapshot_node.left_operand;
        crunch(
          snapshot_node.left_operand,
          0,
          16,
          0,
          20,
          0);
        work_node = operand_node;
        if ( operand_node->opcode != EXPR_INDIRECTION )
        {
          backend_materialize_expression(operand_node, 0);
          work_node = operand_node;
        }
        operand_node = work_node->left_operand;
        work_node = node;
        copy_expression_record(node, operand_node);
        copy_type_header(&work_node->type_header, &snapshot_node.type_header);
        copy_expression_record(&snapshot_node, work_node);
      }
      else if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) != 0 )
      {
        if ( last_statement_symbol )
          last_statement_symbol->flags |= SDS_STATEMENT_CONTAINS_CALL;
        ccm_spill_all_temporaries();
        if ( opcode == EXPR_CALL_WITH_ARGUMENTS )
        {
          operand_node = snapshot_node.left_operand;
          crunch(
            snapshot_node.left_operand,
            0,
            0,
            0,
            48,
            0);
          ccm_release_tree_registers((int)operand_node);
          work_node = node;
          opcode = EXPR_CALL_NO_ARGUMENTS;
          node->opcode = EXPR_CALL_NO_ARGUMENTS;
          work_node->left_operand = work_node->right_operand;
          copy_expression_record(&snapshot_node, work_node);
        }
        copy_type_header(&source_type, &snapshot_node.left_operand->type_header);
        ccm_header_base_step(&source_type, &conversion_type);
        needs_hidden_result = 0;
        if ( !header_is_void(&conversion_type) )
        {
          return_type_class = backend_type_class(&conversion_type);
          result_rule = backend_select_result_rule(return_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            if ( opcode != EXPR_CALL_WITH_RESULT_ADDRESS )
            {
              if ( context_opcode == EXPR_ASSIGN && context_operand_slot && (*context_operand_slot)->opcode == EXPR_INDIRECTION )
              {
                saved_stack.byte_count = pending_stack_pop_bytes;
                saved_stack.region_begin = stack_pop_region_begin;
                saved_stack.region_end = stack_pop_region_end;
                backend_begin_saved_codegen_context();
                second_operand_node = backend_clone_expression_form((*context_operand_slot)->left_operand, 0);
                backend_end_saved_codegen_context();
                pending_stack_pop_bytes = saved_stack.byte_count;
                stack_pop_region_begin = saved_stack.region_begin;
                stack_pop_region_end = saved_stack.region_end;
              }
              else
              {
                report_internal_error(str_bad_non_register_return);
              }
              work_node = node;
              opcode = EXPR_CALL_WITH_RESULT_ADDRESS;
              node->opcode = EXPR_CALL_WITH_RESULT_ADDRESS;
              needs_hidden_result = 1;
              work_node->right_operand = second_operand_node;
              copy_expression_record(&snapshot_node, work_node);
            }
          }
        }
        argument_stack_bytes = snapshot_node.argument_stack_bytes;
        operand_node = snapshot_node.left_operand;
        saved_stack.byte_count = pending_stack_pop_bytes;
        saved_stack.region_begin = stack_pop_region_begin;
        saved_stack.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        crunch(
          operand_node,
          0,
          0,
          0,
          needs_hidden_result ? EXPR_CALL_WITH_RESULT_ADDRESS : 0,
          needs_hidden_result ? &operand_node : 0);
        inst(backend_parent_rules_by_opcode[opcode], node, 0, 0);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_stack.byte_count;
        stack_pop_region_begin = saved_stack.region_begin;
        stack_pop_region_end = saved_stack.region_end;
        ccm_release_tree_registers((int)operand_node);
        scratch_registers_used |= scratch_registers;
        ccm_note_call_clobbers();
        invalidate_memory_class(char_type_class);
        work_node = node;
        if ( context_opcode == EXPR_VOID || header_is_void(work_node) )
        {
          work_node->opcode = EXPR_VOID;
        }
        else if ( requires_nonregister_path )
        {
          work_node->opcode = EXPR_INDIRECTION;
          work_node->flags = 0;
          if ( context_opcode == EXPR_ASSIGN && context_operand_slot && (*context_operand_slot)->opcode == EXPR_INDIRECTION )
            operand_node = backend_clone_expression_form((*context_operand_slot)->left_operand, 0);
          else
            report_internal_error(str_bad_non_register_return_value);
          work_node = node;
          node->left_operand = operand_node;
        }
        else
        {
          work_node->opcode = EXPR_REGISTER;
          work_node->register_id = (unsigned int)result_rule->opcode_dependent_aux;
          tmpreg(result_rule, 0);
        }
        descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(&source_type);
        if ( !descriptor )
          report_internal_error(str_crunch_no_barg);
        if ( (descriptor->flags_and_parameter_count & SDS_FUNCTION_CALLEE_POPS_ARGUMENTS) != 0 )
        {
          if ( ccm_internal_stack_adjustment )
          {
            format_number(stack_offset_text, argument_stack_bytes, 0);
            lib_fprintf(asm_output, str_stk, stack_offset_text);
          }
        }
        else
        {
          emit_stack_pop(argument_stack_bytes);
        }
        copy_expression_record(&snapshot_node, node);
      }
      else if ( opcode == EXPR_COMMA || opcode == EXPR_COMMA_KEEP_OPERANDS )
      {
        operand_node = snapshot_node.left_operand;
        crunch(
          snapshot_node.left_operand,
          0,
          0,
          0,
          context_opcode,
          context_operand_slot);
        ccm_release_tree_registers((int)operand_node);
        work_node = node;
        if ( opcode != EXPR_COMMA_KEEP_OPERANDS )
          copy_type_header(&conversion_type, &work_node->type_header);
        third_arm = work_node->right_operand;
        copy_expression_record(work_node, third_arm);
        if ( opcode != EXPR_COMMA_KEEP_OPERANDS )
          copy_type_header(&work_node->type_header, &conversion_type);
refresh_node_snapshot:
        copy_expression_record(&snapshot_node, work_node);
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
      if ( snapshot_node.opcode != EXPR_CONSTANT || (snapshot_node.flags & EXPR_STACK_OFFSET) != 0 )
      {
        work_node = node;
        node->opcode = EXPR_TEST_VALUE;
        snapshot_copy_node = backend_copy_expression_node(&snapshot_node);
        work_node->left_operand = snapshot_copy_node;
        copy_type_header(&work_node->type_header, int_type_header);
        crunch(node, 0, 1, 0, context_opcode, context_operand_slot);
        copy_expression_record(&snapshot_node, node);
      }
      else
      {
        constant_condition(node, &condition_probe);
        work_node = node;
        node->opcode = EXPR_CONDITION_CODES;
        if ( condition_probe )
          work_node->condition_code = (unsigned int)branch_always_code;
        else
          work_node->condition_code = (unsigned int)condition_never_code;
        copy_type_header(&work_node->type_header, int_type_header);
        copy_expression_record(&snapshot_node, work_node);
      }
      goto restore_policy_and_return;
    }
    if ( (request_flags & 1) != 0 || opcode != EXPR_CONDITION_CODES )
      break;
    branch_condition_text = branch_condition_names[snapshot_node.condition_code];
    condition_rules = condition_rule_list(snapshot_node.condition_code);
    rewritten_operand = backend_copy_expression_node(&snapshot_node);
    rewritten_operand = make_register_load(rewritten_operand, 0xFFFFFFFF);
    work_node = node;
    copy_expression_record(node, rewritten_operand);
    copy_expression_record(&snapshot_node, work_node);
    rewritten_operand = snapshot_node.left_operand;
    backend_match_operand_rule_list(
      condition_rules,
      snapshot_node.left_operand,
      ccm_busy_register_mask,
      -1,
      0);
    if ( backend_pending_node && backend_pending_rule->node_opcode == EXPR_REGISTER )
    {
      result_rule = backend_pending_rule;
      load(backend_pending_rule, backend_pending_node, 64);
      if ( !backend_match_operand_rule_list(condition_rules, rewritten_operand, 0, -1, 0) )
        report_internal_error(str_crunch_3);
      backend_invalidate_register_mask(register_masks[result_rule->opcode_dependent_aux]);
      rputs(backend_operand_text, asm_output);
      work_node = node;
      copy_expression_record(node, rewritten_operand);
      copy_expression_record(&snapshot_node, work_node);
      goto restore_policy_and_return;
    }
    rewritten_operand = backend_copy_expression_node(snapshot_node.right_operand);
    opcode = EXPR_CONDITIONAL;
    zero_value_node = make_int_constant(0);
    typed_zero_value_node = backend_convert_expression_type(zero_value_node, &snapshot_node.type_header);
    one_value_node = make_int_constant(1u);
    typed_one_value_node = backend_convert_expression_type(one_value_node, &snapshot_node.type_header);
    rewritten_operand = make_ternary_node(
                         opcode,
                         rewritten_operand,
                         typed_one_value_node,
                         typed_zero_value_node,
                         &snapshot_node);
    work_node = node;
    copy_expression_record(node, rewritten_operand);
    copy_expression_record(&snapshot_node, work_node);
lower_conditional_node:
    /* Select a rule for the condition and both result operands. */
    operand_node = snapshot_node.left_operand;
    second_operand_node = snapshot_node.right_operand;
    third_arm = snapshot_node.third_operand;
    if ( (request_flags & 1) != 0 )
    {
      third_arm_condition = -1;
      second_arm_condition = -1;
      if ( second_operand_node->opcode == EXPR_CONSTANT && (second_operand_node->flags & EXPR_STACK_OFFSET) == 0 )
        second_arm_condition = test_condition(second_operand_node, 0);
      if ( third_arm->opcode == EXPR_CONSTANT && (third_arm->flags & EXPR_STACK_OFFSET) == 0 )
        third_arm_condition = test_condition(third_arm, 0);
      if ( second_arm_condition == -1 || third_arm_condition == -1 )
      {
        if ( jump_pair )
        {
          if ( second_arm_condition == -1 )
          {
            branch_label = ccm_new_internal_name_id();
            jump_on_condition((int)negate_in_place(operand_node), branch_label, str_empty_inverted_jump);
            saved_stack.byte_count = pending_stack_pop_bytes;
            saved_stack.region_begin = stack_pop_region_begin;
            saved_stack.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            first_jump_label = jump_pair_first_label((int)jump_pair);
            jump_on_condition((int)second_operand_node, first_jump_label, str_empty_second_operand_jump);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_stack.byte_count;
            stack_pop_region_begin = saved_stack.region_begin;
            stack_pop_region_end = saved_stack.region_end;
            second_jump_label = jump_pair_second_label((unsigned int *)jump_pair);
            clear_and_jump(branch_always_code, second_jump_label, str_empty_always_jump);
            emit_label_symbol(branch_label, 8);
            saved_stack.byte_count = pending_stack_pop_bytes;
            saved_stack.region_begin = stack_pop_region_begin;
            saved_stack.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_condition = test_condition(third_arm, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_stack.byte_count;
            stack_pop_region_begin = saved_stack.region_begin;
            stack_pop_region_end = saved_stack.region_end;
            work_node = node;
            node->opcode = EXPR_CONDITION_CODES;
            work_node->condition_code = second_arm_condition;
            copy_expression_record(&snapshot_node, work_node);
          }
          else
          {
            if ( branch_always_code == second_arm_condition )
              selected_jump_label = jump_pair_first_label((int)jump_pair);
            else
              selected_jump_label = jump_pair_second_label((unsigned int *)jump_pair);
            jump_on_condition((int)operand_node, selected_jump_label, str_empty_selected_jump);
            saved_stack.byte_count = pending_stack_pop_bytes;
            saved_stack.region_begin = stack_pop_region_begin;
            saved_stack.region_end = stack_pop_region_end;
            backend_begin_saved_codegen_context();
            second_arm_condition = test_condition(third_arm, jump_pair);
            backend_end_saved_codegen_context();
            pending_stack_pop_bytes = saved_stack.byte_count;
            stack_pop_region_begin = saved_stack.region_begin;
            stack_pop_region_end = saved_stack.region_end;
            work_node = node;
            node->opcode = EXPR_CONDITION_CODES;
            work_node->condition_code = second_arm_condition;
            copy_expression_record(&snapshot_node, work_node);
          }
        }
      }
      else
      {
        if ( third_arm_condition == second_arm_condition )
        {
          operand_node = effects_of((int)operand_node);
          if ( operand_node )
          {
            work_node = node;
            node->left_operand = operand_node;
            copy_expression_record(&snapshot_node, work_node);
            crunch(operand_node, 0, 0, 0, 4, 0);
            ccm_release_tree_registers((int)operand_node);
          }
        }
        else if ( branch_always_code == second_arm_condition )
        {
          second_arm_condition = test_condition(operand_node, jump_pair);
        }
        else
        {
          inverted_condition_node = negate_in_place(operand_node);
          second_arm_condition = test_condition(inverted_condition_node, jump_pair);
        }
        work_node = node;
        node->opcode = EXPR_CONDITION_CODES;
        work_node->condition_code = second_arm_condition;
        copy_expression_record(&snapshot_node, work_node);
      }
    }
    if ( (char)snapshot_node.opcode == opcode )
    {
      branch_label = ccm_new_internal_name_id();
      jump_on_condition((int)negate_in_place(operand_node), branch_label, str_empty_inverted_jump_2);
      if ( second_operand_node )
      {
        saved_stack.byte_count = pending_stack_pop_bytes;
        saved_stack.region_begin = stack_pop_region_begin;
        saved_stack.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != EXPR_CONDITIONAL || header_is_void(second_operand_node) )
        {
          crunch(second_operand_node, 0, 0, 0, 0, 0);
        }
        else
        {
          second_arm_type_class = backend_type_class(&second_operand_node->type_header);
          result_rule = backend_select_arm_result_rule(second_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            crunch(second_operand_node, 0, 0, 0, 0, 0);
            store_arm_through_rule(result_rule, second_operand_node);
          }
          else
          {
            crunch(second_operand_node, result_rule, 0, 0, 0, 0);
            load(result_rule, second_operand_node, 0);
          }
        }
        if ( third_arm )
          ccm_release_tree_registers((int)second_operand_node);
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_stack.byte_count;
        stack_pop_region_begin = saved_stack.region_begin;
        stack_pop_region_end = saved_stack.region_end;
      }
      false_value_node = make_int_constant(0);
      work_node = node;
      node->right_operand = false_value_node;
      copy_expression_record(&snapshot_node, work_node);
      join_label = ccm_new_internal_name_id();
      clear_and_jump(branch_always_code, join_label, str_empty_join_jump);
      emit_label_symbol(branch_label, 8);
      if ( third_arm )
      {
        saved_stack.byte_count = pending_stack_pop_bytes;
        saved_stack.region_begin = stack_pop_region_begin;
        saved_stack.region_end = stack_pop_region_end;
        backend_begin_saved_codegen_context();
        if ( opcode != EXPR_CONDITIONAL || header_is_void(third_arm) )
        {
          crunch(third_arm, 0, 0, 0, 0, 0);
        }
        else
        {
          third_arm_type_class = backend_type_class(&third_arm->type_header);
          result_rule = backend_select_arm_result_rule(third_arm_type_class, &requires_nonregister_path);
          if ( requires_nonregister_path )
          {
            crunch(third_arm, 0, 0, 0, 0, 0);
            store_arm_through_rule(result_rule, third_arm);
          }
          else
          {
            crunch(
              third_arm,
              result_rule,
              0,
              0,
              0,
              0);
            load(result_rule, third_arm, 0);
          }
        }
        backend_end_saved_codegen_context();
        pending_stack_pop_bytes = saved_stack.byte_count;
        stack_pop_region_begin = saved_stack.region_begin;
        stack_pop_region_end = saved_stack.region_end;
      }
      if ( opcode == EXPR_CONDITIONAL )
      {
        work_node = node;
        if ( !third_arm )
          third_arm = second_operand_node;
        copy_expression_record(work_node, third_arm);
        copy_type_header(&work_node->type_header, &snapshot_node.type_header);
        copy_expression_record(&snapshot_node, work_node);
      }
      else
      {
        if ( third_arm || second_operand_node )
        {
          if ( third_arm )
            ccm_release_tree_registers((int)third_arm);
          else
            ccm_release_tree_registers((int)second_operand_node);
        }
        work_node = node;
        node->opcode = EXPR_VOID;
        copy_expression_record(&snapshot_node, work_node);
      }
      emit_label_symbol(join_label, 8);
    }
  }
  if ( snapshot_node.opcode == EXPR_CONSTANT
    && (snapshot_node.flags & EXPR_STACK_OFFSET) == 0
    && literal_fold_mode
    && (literal_fold_mode == 1 || context_opcode != EXPR_VOID && context_opcode != EXPR_ASSIGN)
    && ccm_header_is_floating(&snapshot_node) )
  {
    snapshot_node.type_header.kind_qualifiers |= CCM1Q_TYPE_CONST;
    literal_symbol = float_constant_label(&snapshot_node.type_header,
                                          &snapshot_node.constant_word);
    rewritten_operand = (SdsExpression *)make_symbol_value((int)literal_symbol,
                                                            (int)&snapshot_node.type_header, 0);
    work_node = node;
    copy_expression_record(node, rewritten_operand);
    copy_expression_record(&snapshot_node, work_node);
  }
restore_policy_and_return:
  result = compiler_options.select_volatile_instruction_rules;
  if ( compiler_options.select_volatile_instruction_rules )
  {
    result = restore_policy_on_exit;
    if ( restore_policy_on_exit )
      return set_instruction_rule_mode(0);
  }
  return result;
}
