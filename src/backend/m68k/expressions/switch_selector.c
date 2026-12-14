/* Normalize the switch selector and guard its range. */
#include "compiler_abi.h"
#include "assembly_output.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"
#include "switch_strategy.h"
#include "type_queries.h"

int enum_kind_code(SdsTypeHeader *type_header);
SdsExpression *backend_copy_expression_node(const void *);
void codexp(SdsInstructionRule *, SdsTypeHeader *);
extern char str_default[];
int integer_class_of_size(int object_size);
extern unsigned int int_type_header[2];
extern unsigned int register_masks[24];
SdsInstructionRule *switch_rules(int selector_class);
extern int registers_taken;
void invalidate_dependency_mask(unsigned int invalidated_mask);

int switch_prepare(SdsSourceFlowBlock *block, unsigned int *base_out, int *bias_out,
                   const SdsSwitchOffset *range)
{
  SdsExpression *tree_copy;
  SdsExpression *base_constant;
  SdsExpression *negated_base;
  SdsExpression *limit_constant;
  SdsExpression *source;
  SdsExpression *selector;
  SdsTypeHeader target_type;
  SdsTypeHeader *type_header;
  SdsExpression *selector_copy;
  unsigned int default_label;
  int bias;

  selector = block->branch_expression;
  type_header = &selector->type_header;
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    target_type.kind_qualifiers = enum_kind_code(type_header);
    target_type.derivation_count = 0;
    tree_copy = copy_expression_tree(selector);
    source = backend_convert_expression_type(tree_copy, &target_type);
    copy_expression_record(selector, source);
  }
  type_header->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
  target_type = *type_header;
  *base_out = range->base;
  bias = range->shift;
  if ( bias && *base_out )
  {
    if ( range->subtract_before_shift )
      *bias_out = -1;
    else
      *bias_out = 1;
  }
  else
  {
    *bias_out = 0;
  }
  if ( bias && !range->subtract_before_shift )
    emit_selector_rotation(selector, bias);
  if ( *base_out )
  {
    selector_copy = backend_copy_expression_node(selector);
    base_constant = make_typed_constant(*base_out, (unsigned int *)&target_type);
    negated_base = make_negate(base_constant);
    selector_copy = make_assignment(EXPR_ADD_ASSIGN, selector_copy, negated_base);
    codexp(0, &selector_copy->type_header);
  }
  if ( bias && range->subtract_before_shift )
    emit_selector_rotation(selector, bias);
  selector_copy = backend_copy_expression_node(selector);
  limit_constant = make_typed_constant(range->span, (unsigned int *)&target_type);
  selector_copy = make_binary_node(EXPR_GREATER, selector_copy, limit_constant, &target_type);
  default_label = block->branch_target->emission_label;
  emit_conditional_branch(selector_copy, default_label, str_default);
  return bias;
}

int switch_range(SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range)
{
  SdsExpression *tree_copy;
  SdsExpression *limit_constant;
  SdsInstructionRule *switch_rule;
  SdsExpression *converted_selector;
  SdsExpression *source;
  unsigned int new_mask;
  unsigned int high_bound;
  unsigned int old_mask;
  SdsExpression *node;
  SdsTypeHeader target_type;
  SdsTypeHeader *type_header;
  SdsExpression *limit_compare;

  node = block->branch_expression;
  type_header = &node->type_header;
  if ( (node->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    /* selects a primitive integer with zero derivations. */
    target_type = (SdsTypeHeader){
      .kind_qualifiers = enum_kind_code(type_header)
    };
    tree_copy = copy_expression_tree(node);
    source = backend_convert_expression_type(tree_copy, &target_type);
    copy_expression_record(node, source);
    type_header = &node->type_header;
  }
  type_header->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
  target_type = *type_header;
  if ( range->shift )
    emit_selector_rotation(node, range->shift);
  high_bound = range->limit;
  if ( high_bound )
  {
    /* sets a primitive unsigned kind with zero derivations.
     * Its derivation index and table do not participate in this conversion. */
    SdsTypeHeader range_type = {
      .kind_qualifiers = integer_class_of_size(range->entry_bytes) | CCM1Q_TYPE_UNSIGNED
    };
    limit_compare = backend_copy_expression_node(node);
    limit_constant = make_typed_constant(high_bound, (unsigned int *)&target_type);
    limit_compare = make_binary_node(EXPR_GREATER_EQUAL, limit_compare, limit_constant, int_type_header);
    emit_conditional_branch(limit_compare, block->branch_target->emission_label, str_default);
    old_mask = register_masks[node->register_id];
    target_type = range_type;
    converted_selector = backend_convert_expression_type(node, &target_type);
    switch_rule = switch_rules(backend_type_class(&target_type));
    codexp(switch_rule, &converted_selector->type_header);
    registers_taken &= ~old_mask;
    new_mask = register_masks[node->register_id];
    registers_taken |= new_mask;
    if ( ((old_mask ^ new_mask) & old_mask) != 0 )
      invalidate_dependency_mask(old_mask & (old_mask ^ new_mask));
  }
  return range->shift;
}
