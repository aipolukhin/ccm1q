#include "compiler_abi.h"
#include "compiler_operators.h"
#include "switch_strategy.h"

int enum_kind_code(SdsTypeHeader *type_header);
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
void copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
unsigned int t_gror(SdsTypeHeader *type_header, unsigned int);
int integer_class_of_size(int object_size);
SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *make_typed_constant(unsigned int, unsigned int *);
SdsExpression *make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
void emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
extern unsigned int register_masks[24];
int backend_type_class(SdsTypeHeader *type_header);
SdsInstructionRule *switch_rules(int selector_class);
void codexp(SdsInstructionRule *, SdsTypeHeader *);
extern int registers_taken;
void invalidate_dependency_mask(unsigned int invalidated_mask);
int switch_range(SdsSourceFlowBlock *block, const SdsSwitchNarrowing *range)
{
  SdsExpression *tree_copy;
  SdsExpression *limit_constant;
  SdsInstructionRule *switch_rule;
  SdsExpression *converted_selector;
  ccm1q_expression_view *source;
  unsigned int new_mask;
  unsigned int high_bound;
  unsigned int old_mask;
  SdsExpression *node;
  SdsTypeHeader target_type;
  SdsTypeHeader *type_header;
  SdsTypeHeader *limit_compare;

  node = block->branch_expression;
  type_header = &node->type_header;
  if ( (node->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    /* selects a primitive integer with zero derivations. */
    target_type = (SdsTypeHeader){
      .kind_qualifiers = enum_kind_code(type_header)
    };
    tree_copy = copy_expression_tree((unsigned int *)node);
    source = (ccm1q_expression_view *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_expression_view *)node, source);
    type_header = &node->type_header;
  }
  type_header->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
  target_type = *type_header;
  if ( range->shift )
    t_gror(&node->type_header, range->shift);
  high_bound = range->limit;
  if ( high_bound )
  {
    /* sets a primitive unsigned kind with zero derivations.
     * Its derivation index and table do not participate in this conversion. */
    SdsTypeHeader range_type = {
      .kind_qualifiers = integer_class_of_size(range->entry_bytes) | CCM1Q_TYPE_UNSIGNED
    };
    limit_compare = (SdsTypeHeader *)backend_copy_expression_node(node);
    limit_constant = make_typed_constant(high_bound, (unsigned int *)&target_type);
    limit_compare = (SdsTypeHeader *)make_node(EXPR_GREATER_EQUAL, (unsigned int)limit_compare, (unsigned int)limit_constant, int_type_header);
    emit_conditional_branch(limit_compare, block->branch_target->emission_label, str_default);
    old_mask = register_masks[node->value_or_left];
    target_type = range_type;
    converted_selector = backend_convert_expression_type(node, &target_type);
    switch_rule = switch_rules(backend_type_class(&target_type));
    codexp(switch_rule, &converted_selector->type_header);
    registers_taken &= ~old_mask;
    new_mask = register_masks[node->value_or_left];
    registers_taken |= new_mask;
    if ( ((old_mask ^ new_mask) & old_mask) != 0 )
      invalidate_dependency_mask(old_mask & (old_mask ^ new_mask));
  }
  return range->shift;
}
