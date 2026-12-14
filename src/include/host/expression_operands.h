#ifndef CCM1Q_EXPRESSION_OPERANDS_H
#define CCM1Q_EXPRESSION_OPERANDS_H

#include "../compiler_records.h"
#include "compiler_operators.h"

static inline int expression_is_literal(const SdsExpression *expression)
{
    return expression->opcode == EXPR_CONSTANT && !(expression->flags & EXPR_STACK_OFFSET);
}

SdsExpression *copy_expression_tree(const void *source);
SdsExpression *trkenr_value(const SdsExpression *register_node);
SdsExpression *backend_clone_expression_form(SdsExpression *source, int tracking_mode);
SdsExpression *cxx_copy_saved_argument_tree(const SdsExpression *saved_expression,
                                            SdsSymbol *previous_formals, SdsSymbol **active_formals);
SdsExpression *cxx_call_with_implicit_object(SdsSymbol *method, SdsExpression *object,
                                             SdsExpression *arguments);
SdsExpression *cxx_copy_stable_object_expression(const void *source);
SdsExpression *decay_operand(void *operand_record);
int constant_condition(SdsExpression *condition, unsigned char *truth_value);

SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int convert_struct_value(SdsTypeHeader *target_type, SdsExpression **value, int context);
SdsExpression *make_call_node(int opcode, SdsExpression *callee, SdsExpression *arguments,
                              unsigned int argument_stack_bytes, const SdsTypeHeader *result_type);
char *constant_text(char *text_out, const SdsExpression *node, int plain_format);
SdsExpression *allocate_expression(void);
SdsExpression *make_int_constant(int value);
SdsExpression *make_binary_expression(int opcode, SdsExpression *left, SdsExpression *right);
SdsExpression *make_shift_expression(int opcode, SdsExpression *value, SdsExpression *count);
SdsExpression *multiply_by_constant(SdsExpression *constant, SdsExpression *operand);
SdsExpression *make_typed_constant(unsigned int value, const void *type_header);
SdsExpression *make_comma_expression(int opcode, void *left_operand, void *right_operand);
SdsExpression *make_logical_not(void *operand_record);

SdsExpression *make_assignment(int opcode, SdsExpression *target, SdsExpression *value);
SdsExpression *make_indirection(void *operand_record);
SdsExpression *make_unary_node(unsigned char opcode, void *operand, const void *type_header);
SdsExpression *make_binary_node(unsigned char opcode, void *left, void *right, const void *type_header);
SdsExpression *make_ternary_node(unsigned char opcode, void *test, void *then_value, void *else_value,
                                 const void *type_header);
SdsExpression *make_register_node(int register_id, const void *type_header);
SdsExpression *make_register_load(void *value, int register_id);
SdsExpression *make_register_store(void *target, int register_id);

unsigned int ccm_expression_identity(const SdsExpression *tree);
int expressions_equal(const SdsExpression *left, const SdsExpression *right, int comparison_mode);
int has_side_effects(const SdsExpression *node);
void reset_expression_rewrite_state(SdsExpression *node);
SdsExpression *only_effects(SdsExpression *node, SdsExpression **pending);
SdsExpression *effects_of(SdsExpression *node);
SdsExpression *check_const_assignments(SdsExpression *node);
SdsExpression *make_symbol_reference(SdsSymbol *symbol, SdsTypeHeader *type_header, int clear_const);
SdsExpression *make_symbol_value(SdsSymbol *symbol, SdsTypeHeader *type_header, int clear_const);
SdsExpression *make_symbol_node(SdsSymbol *symbol, SdsTypeHeader *source);
int same_expression(const SdsExpression *left, const SdsExpression *right);

void ccm_walk_tree_preorder(SdsExpression *node, void (*visit)(SdsExpression *));
int tree_has_opcode(SdsExpression *node, char wanted_opcode);
int expression_has_indirection(SdsExpression *node);

SdsExpression *make_variable_node(SdsSymbol *symbol);
SdsExpression *make_temporary(SdsTypeHeader *type_header);
SdsExpression *make_address_of_function(SdsExpression *operand);
SdsExpression *make_conditional(SdsExpression *condition, SdsExpression *first_value,
                                SdsExpression *second_value);
SdsExpression *make_negate(SdsExpression *node);
SdsExpression *make_address_of(SdsExpression *node);
SdsExpression *make_complement(SdsExpression *node);
SdsExpression *make_unary_plus(SdsExpression *node);
SdsExpression *make_increment(SdsExpression *node, int increment, int postfix);
SdsExpression *make_member_offset_constant(int offset, SdsTypeHeader *type);
SdsExpression *make_division_expression(SdsExpression *dividend, SdsExpression *divisor,
                                        int exact_division);
SdsExpression *frame_off(unsigned int offset, SdsTypeHeader *type_header);

int count_flagged_nodes(SdsExpression *node, short node_flags);
int count_expression_occurrences(SdsExpression *tree, const SdsExpression *target);
SdsExpression *find_first_same_expression(SdsExpression *tree, const SdsExpression *target);
SdsExpression *find_single_occurrence(SdsExpression *tree, const SdsExpression *target);
void count_same_expression(SdsExpression *node);
#ifndef CCM1Q_DATA_SECTION
extern SdsExpression *first_same_expression;
extern const SdsExpression *same_expression_target;
extern int same_expression_count;
SdsExpression *negate_in_place(SdsExpression *destination);

#endif

SdsExpression *negate_in_place(SdsExpression *destination);

void append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);

#endif
