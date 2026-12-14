/* Clone an expression form after resolving addressing forms that require rewriting,
 * subject to tracking mode. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"

SdsExpression *make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
SdsExpression *backend_copy_expression_node(const void *);
int crunch(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern int clone_dependency_mask;
extern unsigned int register_masks[24];
SdsExpression *trkenr_value(int);
extern int registers_taken;
void ccm_walk_temporary_register_nodes(int, void (*)(int, int), int);
void backend_materialize_expression(SdsExpression *node, int mode);
int backend_type_class(SdsTypeHeader *type_header);
extern char clone_memory_class;
unsigned int alias_class_merge(int, int);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
SdsExpression *backend_clone_expression_form(SdsExpression *clone_source, int tracking_mode)
{
  SdsExpression *scale_copy;
  char merged_class;
  ccm1q_u32 register_index;
  SdsExpression *index_right;
  unsigned int index_type[2];
  SdsExpression *index_left;
  SdsExpression *rebuilt_index;
  SdsExpression *operand_clone;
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
      index_left = clone_source->left_operand;
      index_right = clone_source->right_operand;
      copy_type_header(index_type, index_left);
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
      ccm_walk_temporary_register_nodes((int)clone_source, (void (*)(int, int))backend_materialize_expression, 0);
    }
  }
  node_copy = backend_copy_expression_node(clone_source);
  opcode = (char)node_copy->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
  {
    if ( tracking_mode
      && opcode == EXPR_INDIRECTION
      && (node_copy->flags & 3) == 0
      && !ccm_qualifier_test(&node_copy->type_header, CCM1Q_TYPE_CONST, 1u) )
    {
      if ( (node_copy->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
        merged_class = (char)node_copy->saved_type_class;
      else
        merged_class = backend_type_class(&node_copy->type_header);
      clone_memory_class = alias_class_merge(clone_memory_class, merged_class);
    }
    operand_clone = backend_clone_expression_form(clone_source->left_operand, tracking_mode);
    if ( tracking_mode && !operand_clone )
      return 0;
    node_copy->left_operand = operand_clone;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    {
      operand_clone = backend_clone_expression_form(clone_source->right_operand, tracking_mode);
      if ( tracking_mode && !operand_clone )
        return 0;
      node_copy->right_operand = operand_clone;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
      {
        operand_clone = backend_clone_expression_form(clone_source->third_operand, tracking_mode);
        if ( tracking_mode && !operand_clone )
          return 0;
        node_copy->third_operand = operand_clone;
      }
    }
  }
  return node_copy;
}
