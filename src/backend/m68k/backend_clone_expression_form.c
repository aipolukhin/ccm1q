/* Clone an expression form after resolving addressing forms that require rewriting,
 * subject to tracking mode. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl crunch(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern int clone_dependency_mask;
extern unsigned int register_masks[24];
extern SdsExpression *__cdecl trkenr_value(int);
extern int registers_taken;
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int);
extern void __cdecl backend_materialize_expression(SdsExpression *node, int mode);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern char clone_memory_class;
extern unsigned int __cdecl alias_class_merge(int, int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *__cdecl backend_clone_expression_form(SdsExpression *clone_source, int tracking_mode);

SdsExpression *__cdecl backend_clone_expression_form(SdsExpression *clone_source, int tracking_mode)
{
  SdsExpression *scale_copy;
  char merged_class;
  ccm1q_u32 register_index;
  const void *index_right;
  unsigned int index_type[2];
  unsigned int *index_left;
  SdsExpression *rebuilt_index;
  SdsExpression *operand_clone;
  SdsTypeHeader *copy_type;
  SdsExpression *node_copy;
  int opcode;

  if ( !clone_source )
    return 0;
  opcode = (char)clone_source->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_DIRECT_EFFECT) != 0 || opcode == EXPR_DECREMENT_IN_PLACE || opcode == EXPR_INCREMENT_IN_PLACE || opcode == EXPR_CONDITION_CODES )
  {
    if ( tracking_mode )
      return 0;
    if ( opcode == EXPR_DECREMENT_IN_PLACE || opcode == EXPR_INCREMENT_IN_PLACE )
    {
      index_left = (unsigned int *)clone_source->value_or_left;
      index_right = (const void *)clone_source->high_word_or_right;
      copy_words8(index_type, index_left);
      rebuilt_index = make_node(EXPR_ADD_ASSIGN, (unsigned int)index_left, (unsigned int)index_right, index_type);
      if ( opcode == EXPR_DECREMENT_IN_PLACE )
      {
        scale_copy = backend_copy_expression_node(index_right);
        scale_copy->value_or_left = -scale_copy->value_or_left;
        rebuilt_index = make_node(EXPR_ADD, (unsigned int)rebuilt_index, (unsigned int)scale_copy, index_type);
      }
      ccm_copy_bytes_forward(clone_source, rebuilt_index, sizeof(SdsExpression));
      opcode = (char)clone_source->opcode;
    }
    crunch(clone_source, 0, 0, 0, 0, 0);
    opcode = (char)clone_source->opcode;
  }
  if ( opcode == EXPR_REGISTER )
  {
    if ( tracking_mode )
    {
      register_index = clone_source->value_or_left;
      if ( register_index == -1 )
        return 0;
      if ( (register_masks[register_index] & registers_taken) != 0 )
      {
        clone_dependency_mask |= register_masks[register_index];
      }
      else
      {
        clone_source = trkenr_value((int)clone_source);
        if ( !clone_source )
          return 0;
      }
    }
    else
    {
      ccm_walk_temporary_register_nodes((int)clone_source, (void (__cdecl *)(int, int))backend_materialize_expression, 0);
    }
  }
  node_copy = backend_copy_expression_node(clone_source);
  copy_type = &node_copy->type_header;
  opcode = (char)node_copy->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    if ( tracking_mode
      && opcode == EXPR_INDIRECTION
      && (*(unsigned short *)&copy_type[1].kind_qualifiers & 3) == 0
      && !ccm_qualifier_test(copy_type, 0x40u, 1u) )
    {
      if ( (*(unsigned short *)&copy_type[1].kind_qualifiers & 4) != 0 )
        merged_class = (char)copy_type[5].derivation_table;
      else
        merged_class = backend_type_class(copy_type);
      clone_memory_class = alias_class_merge(clone_memory_class, merged_class);
    }
    operand_clone = backend_clone_expression_form((ccm1q_expression_view *)clone_source->value_or_left, tracking_mode);
    if ( tracking_mode && !operand_clone )
      return 0;
    node_copy->value_or_left = (unsigned int)operand_clone;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    {
      operand_clone = backend_clone_expression_form((ccm1q_expression_view *)clone_source->high_word_or_right, tracking_mode);
      if ( tracking_mode && !operand_clone )
        return 0;
      node_copy->high_word_or_right = (unsigned int)operand_clone;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
      {
        operand_clone = backend_clone_expression_form((ccm1q_expression_view *)clone_source->flags_or_third, tracking_mode);
        if ( tracking_mode && !operand_clone )
          return 0;
        node_copy->flags_or_third = (unsigned int)operand_clone;
      }
    }
  }
  return node_copy;
}
