#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl enum_kind_code(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl t_gror(SdsTypeHeader *type_header, unsigned int);
extern int __cdecl integer_class_of_size(int object_size);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern unsigned int int_type_header[2];
extern void __cdecl emit_conditional_branch(SdsTypeHeader *, unsigned int, char *Source);
extern char str_default[];
extern unsigned int register_masks[24];
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl switch_rules(int selector_class);
extern void __cdecl codexp(SdsInstructionRule *, SdsTypeHeader *);
extern int registers_taken;
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask);
int __cdecl switch_range(int switch_action, unsigned int *range);

int __cdecl switch_range(int switch_action, unsigned int *range)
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

  node = *(SdsExpression **)(switch_action + 48);
  type_header = &node->type_header;
  if ( (node->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
  {
    /* selects a primitive integer with zero derivations. */
    target_type = (SdsTypeHeader){
      .kind_qualifiers = enum_kind_code(type_header)
    };
    tree_copy = copy_expression_tree(node);
    source = (ccm1q_expression_view *)backend_convert_expression_type(tree_copy, &target_type);
    copy_words48((ccm1q_expression_view *)node, source);
    type_header = &node->type_header;
  }
  type_header->kind_qualifiers |= CCM1Q_TYPE_UNSIGNED;
  copy_words8(&target_type, type_header);
  if ( *range )
    t_gror(&node->type_header, *range);
  high_bound = range[1];
  if ( high_bound )
  {
    /* sets a primitive unsigned kind with zero derivations.
     * Its derivation index and table do not participate in this conversion. */
    SdsTypeHeader range_type = {
      .kind_qualifiers = integer_class_of_size(range[2]) | 0x20
    };
    limit_compare = (SdsTypeHeader *)backend_copy_expression_node(node);
    limit_constant = make_typed_constant(high_bound, &target_type);
    limit_compare = (SdsTypeHeader *)make_node(EXPR_GREATER_EQUAL, (unsigned int)limit_compare, (unsigned int)limit_constant, int_type_header);
    emit_conditional_branch(limit_compare, *(unsigned int *)(*(unsigned int *)(switch_action + 40) + 12), str_default);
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
  return *range;
}
