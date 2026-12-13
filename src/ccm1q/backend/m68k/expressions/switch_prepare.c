#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl t_gror(SdsTypeHeader *type_header, int);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_negate(SdsExpression *node);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern void __cdecl codexp(SdsInstructionRule *, SdsTypeHeader *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern void __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
int __cdecl switch_prepare(int switch_action, unsigned int *base_out, unsigned int *bias_out, unsigned int *range);

int __cdecl switch_prepare(int switch_action, unsigned int *base_out, unsigned int *bias_out, unsigned int *range)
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

  destination = *(SdsTypeHeader **)(switch_action + 48);
  type_header = destination;
  if ( (destination->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    target_type.kind_qualifiers = enum_kind_code(type_header);
    target_type.derivation_count = 0;
    tree_copy = copy_expression_tree(destination);
    source = (ccm1q_expression_view *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_expression_view *)destination, source);
    type_header = destination;
  }
  type_header->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
  copy_words8(&target_type, type_header);
  *base_out = range[2];
  bias = range[1];
  if ( bias && *base_out )
  {
    if ( *range )
      *bias_out = -1;
    else
      *bias_out = 1;
  }
  else
  {
    *bias_out = 0;
  }
  if ( bias && !*range )
    t_gror(destination, bias);
  if ( *base_out )
  {
    selector_copy = (SdsTypeHeader *)backend_copy_expression_node(destination);
    base_constant = make_typed_constant(*base_out, &target_type);
    negated_base = make_negate(base_constant);
    selector_copy = (SdsTypeHeader *)make_assignment(EXPR_ADD_ASSIGN, (SdsExpression *)selector_copy, negated_base);
    codexp(0, selector_copy);
  }
  if ( bias && *range )
    t_gror(destination, bias);
  selector_copy = (SdsTypeHeader *)backend_copy_expression_node(destination);
  limit_constant = make_typed_constant(range[3], &target_type);
  selector_copy = (SdsTypeHeader *)make_node(EXPR_GREATER, (unsigned int)selector_copy, (unsigned int)limit_constant, &target_type);
  default_label = *(unsigned int *)(*(unsigned int *)(switch_action + 40) + 12);
  emit_conditional_branch(selector_copy, default_label, str_default);
  return bias;
}
