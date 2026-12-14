#include "compiler_abi.h"
#include "assembly_output.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"
#include "switch_strategy.h"

int enum_kind_code(SdsTypeHeader *type_header);
SdsExpression *backend_copy_expression_node(const void *);
void codexp(SdsInstructionRule *, SdsTypeHeader *);
extern char str_default[];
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
