#include "compiler_abi.h"
#include "compiler_operators.h"
#include "switch_strategy.h"

int enum_kind_code(SdsTypeHeader *type_header);
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
void copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
unsigned int t_gror(SdsTypeHeader *type_header, int);
SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *make_typed_constant(unsigned int, unsigned int *);
SdsExpression *make_negate(SdsExpression *node);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
void codexp(SdsInstructionRule *, SdsTypeHeader *);
SdsExpression *make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
void emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
int switch_prepare(SdsSourceFlowBlock *block, unsigned int *base_out, int *bias_out,
                   const SdsSwitchOffset *range)
{
  SdsExpression *tree_copy;
  SdsExpression *base_constant;
  SdsExpression *negated_base;
  SdsExpression *limit_constant;
  ccm1q_expression_view *source;
  SdsTypeHeader *destination;
  SdsTypeHeader target_type;
  SdsTypeHeader *type_header;
  SdsTypeHeader *selector_copy;
  unsigned int default_label;
  int bias;

  destination = &block->branch_expression->type_header;
  type_header = destination;
  if ( (destination->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    target_type.kind_qualifiers = enum_kind_code(type_header);
    target_type.derivation_count = 0;
    tree_copy = copy_expression_tree((unsigned int *)destination);
    source = (ccm1q_expression_view *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_expression_view *)destination, source);
    type_header = destination;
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
    t_gror(destination, bias);
  if ( *base_out )
  {
    selector_copy = (SdsTypeHeader *)backend_copy_expression_node(destination);
    base_constant = make_typed_constant(*base_out, (unsigned int *)&target_type);
    negated_base = make_negate(base_constant);
    selector_copy = (SdsTypeHeader *)make_assignment(EXPR_ADD_ASSIGN, (SdsExpression *)selector_copy, negated_base);
    codexp(0, selector_copy);
  }
  if ( bias && range->subtract_before_shift )
    t_gror(destination, bias);
  selector_copy = (SdsTypeHeader *)backend_copy_expression_node(destination);
  limit_constant = make_typed_constant(range->span, (unsigned int *)&target_type);
  selector_copy = (SdsTypeHeader *)make_node(EXPR_GREATER, (unsigned int)selector_copy, (unsigned int)limit_constant, (unsigned int *)&target_type);
  default_label = block->branch_target->emission_label;
  emit_conditional_branch(selector_copy, default_label, str_default);
  return bias;
}
