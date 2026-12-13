#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_splitting.h"
#include "symbol_kinds.h"

SdsSourceFlowBlock *bbl_split(SdsSourceFlowBlock *, SdsAction *);
int bbl_aexp(int, SdsExpression *);
int header_is_void(unsigned char *);
SdsExpression *make_logical_not(SdsExpression *);
int bbl_ebcc(int, ccm1q_expression_view *, unsigned int *);
int bbl_beg(int);
int backend_type_class(SdsTypeHeader *type_header);
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path);
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_temporary(SdsTypeHeader *type_header);
SdsExpression *make_address_node(SdsTypeHeader *source);
SdsExpression *copy_expression_tree(unsigned int *);
SdsExpression *make_assignment(int, SdsExpression *, SdsExpression *node);
SdsExpression *make_comma_expression(int, SdsExpression *, SdsExpression *);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
SdsExpression *make_indirection(SdsExpression *);
SdsExpression *split_conditional_values(SdsSourceFlowBlock **block_slot, SdsAction *split_item,
                                       SdsExpression *tree_node, int parent_opcode, unsigned int *changed_flags)
{
  SdsExpression *negated_test;
  int then_type_class;
  SdsExpression *then_copy_store;
  SdsExpression *then_result_copy;
  SdsExpression *then_result_store;
  SdsExpression *then_plain_copy;
  SdsExpression *then_plain_store;
  int else_type_class;
  SdsExpression *else_copy_store;
  SdsExpression *else_result_target;
  SdsExpression *else_result_store;
  SdsExpression *then_copy_value;
  SdsExpression *then_pointer_value;
  SdsExpression *then_plain_value;
  SdsExpression *else_copy_value;
  SdsExpression *else_assigned_value;
  SdsSymbol *else_value_symbol;
  SdsSymbol *else_copy_symbol;
  SdsExpression *else_copy_temporary;
  SdsExpression *else_copy_variable;
  SdsTypeHeader else_pointer_type;
  SdsExpression *else_result_copy;
  int else_needs_memory;
  SdsSymbol *then_value_symbol;
  SdsSymbol *then_copy_symbol;
  SdsExpression *then_copy_temporary;
  SdsExpression *then_copy_variable;
  int then_opcode;
  SdsTypeHeader pointer_type;
  int requires_nonregister_path;
  int test_branch_block;
  int then_block;
  SdsTypeHeader value_type;
  int else_block;
  SdsExpression *else_value;
  SdsExpression *then_value;
  int after_block;
  SdsSourceFlowBlock *continuation_block;
  int then_end_block;
  SdsExpression *result_temporary;
  int via_pointer;
  SdsExpression *comma_right;
  SdsSourceFlowBlock *comma_tail_block;
  unsigned int test_false_block;
  int tree_opcode;

  tree_opcode = tree_node->opcode;
  if ( tree_opcode == EXPR_COMMA )
  {
    *changed_flags |= 1u;
    comma_tail_block = bbl_split(*block_slot, split_item);
    bbl_aexp((int)*block_slot, (SdsExpression *)tree_node->value_or_left);
    *block_slot = comma_tail_block;
    comma_right = (SdsExpression *)tree_node->high_word_or_right;
    if ( !header_is_void((unsigned char *)&tree_node->type_header) )
      comma_right->type_header = tree_node->type_header;
    return split_conditional_values(block_slot, split_item, comma_right, tree_opcode, changed_flags);
  }
  else if ( tree_opcode != EXPR_CONDITIONAL && tree_opcode != EXPR_CONDITIONAL_EFFECTS || parent_opcode == EXPR_VOID || parent_opcode == EXPR_PUSH_ARGUMENT )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
    {
      return tree_node;
    }
    else if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) != 0 )
    {
      if ( tree_opcode != EXPR_PUSH_ARGUMENT || !(tree_node->flags & EXPR_ARGUMENT_CLASS_COPY) )
        tree_node->value_or_left = (unsigned int)split_conditional_values(block_slot, split_item, (SdsExpression *)tree_node->value_or_left, tree_opcode, changed_flags);
      return tree_node;
    }
    else
    {
      if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY) != 0 )
      {
        tree_node->value_or_left = (unsigned int)split_conditional_values(block_slot, split_item, (SdsExpression *)tree_node->value_or_left, tree_opcode, changed_flags);
        tree_node->high_word_or_right = (unsigned int)split_conditional_values(block_slot, split_item, (SdsExpression *)tree_node->high_word_or_right, tree_opcode, changed_flags);
      }
      return tree_node;
    }
  }
  else
  {
    *changed_flags |= 1u;
    continuation_block = bbl_split(*block_slot, split_item);
    negated_test = make_logical_not((SdsExpression *)tree_node->value_or_left);
    test_branch_block = bbl_ebcc((int)*block_slot, (ccm1q_expression_view *)negated_test, &test_false_block);
    then_block = bbl_beg(test_false_block);
    then_value = (SdsExpression *)tree_node->high_word_or_right;
    via_pointer = 0;
    if ( !then_value || header_is_void((unsigned char *)&then_value->type_header) )
    {
      result_temporary = 0;
      then_block = bbl_aexp(then_block, then_value);
    }
    else
    {
      value_type = then_value->type_header;
      then_type_class = backend_type_class(&value_type);
      backend_select_result_rule(then_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        via_pointer = 1;
        make_pointer_type(&value_type, &pointer_type);
        result_temporary = make_temporary(&pointer_type);
        if ( then_value->opcode == EXPR_INDIRECTION )
        {
          then_value = (SdsExpression *)then_value->value_or_left;
          then_value->type_header = pointer_type;
        }
        else
        {
          then_opcode = (char)then_value->opcode;
          if ( (backend_opcode_class_flags[then_opcode] & EXPR_CLASS_LEAF) != 0 )
          {
            then_value = make_address_node(&then_value->type_header);
          }
          else
          {
            then_copy_temporary = make_temporary(&value_type);
            then_copy_value = then_value;
            then_copy_store = copy_expression_tree(then_copy_temporary);
            then_value = make_assignment(EXPR_ASSIGN, then_copy_store, then_copy_value);
            then_copy_variable = (SdsExpression *)then_copy_temporary->value_or_left;
            if ( then_copy_variable->opcode == EXPR_VARIABLE )
            {
              then_copy_symbol = (SdsSymbol *)then_copy_variable->value_or_left;
              then_copy_symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
              then_copy_symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
            }
            then_copy_variable->type_header = pointer_type;
            then_value = make_comma_expression(EXPR_COMMA, then_value, then_copy_variable);
          }
        }
        if ( then_value->opcode == EXPR_VARIABLE )
        {
          then_value_symbol = (SdsSymbol *)then_value->value_or_left;
          then_value_symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
          then_value_symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
        }
        then_pointer_value = then_value;
        then_result_copy = copy_expression_tree(result_temporary);
        then_result_store = make_assignment(EXPR_ASSIGN, then_result_copy, then_pointer_value);
        then_block = bbl_aexp(then_block, then_result_store);
      }
      else
      {
        result_temporary = make_temporary(&value_type);
        then_plain_value = then_value;
        then_plain_copy = copy_expression_tree(result_temporary);
        then_plain_store = make_assignment(EXPR_ASSIGN, then_plain_copy, then_plain_value);
        then_block = bbl_aexp(then_block, then_plain_store);
      }
    }
    then_end_block = ccm1q_record_existing(then_block);
    else_block = bbl_beg(then_end_block);
    set_jump_target(test_branch_block, else_block);
    else_value = (SdsExpression *)tree_node->flags_or_third;
    if ( !else_value || header_is_void((unsigned char *)&else_value->type_header) )
    {
      else_block = bbl_aexp(else_block, else_value);
    }
    else
    {
      value_type = else_value->type_header;
      else_type_class = backend_type_class(&value_type);
      backend_select_result_rule(else_type_class, &else_needs_memory);
      if ( else_needs_memory )
      {
        via_pointer = 1;
        make_pointer_type(&value_type, &else_pointer_type);
        if ( !result_temporary )
          result_temporary = make_temporary(&else_pointer_type);
        else_result_copy = copy_expression_tree(result_temporary);
        else_result_copy->type_header = else_pointer_type;
        if ( else_value->opcode == EXPR_INDIRECTION )
        {
          else_value = (SdsExpression *)else_value->value_or_left;
          else_value->type_header = else_pointer_type;
        }
        else if ( (backend_opcode_class_flags[(char)else_value->opcode] & EXPR_CLASS_LEAF) != 0 )
        {
          else_value = make_address_node(&else_value->type_header);
        }
        else
        {
          else_copy_temporary = make_temporary(&value_type);
          else_copy_value = else_value;
          else_copy_store = copy_expression_tree(else_copy_temporary);
          else_value = make_assignment(EXPR_ASSIGN, else_copy_store, else_copy_value);
          else_copy_variable = (SdsExpression *)else_copy_temporary->value_or_left;
          if ( else_copy_variable->opcode == EXPR_VARIABLE )
          {
            else_copy_symbol = (SdsSymbol *)else_copy_variable->value_or_left;
            else_copy_symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
            else_copy_symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
          }
          else_copy_variable->type_header = else_pointer_type;
          else_value = make_comma_expression(EXPR_COMMA, else_value, else_copy_variable);
        }
        if ( else_value->opcode == EXPR_VARIABLE )
        {
          else_value_symbol = (SdsSymbol *)else_value->value_or_left;
          else_value_symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
          else_value_symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
        }
      }
      else
      {
        if ( !result_temporary )
          result_temporary = make_temporary(&value_type);
        else_result_copy = copy_expression_tree(result_temporary);
        else_result_copy->type_header = value_type;
      }
      else_assigned_value = else_value;
      else_result_target = copy_expression_tree(else_result_copy);
      else_result_store = make_assignment(EXPR_ASSIGN, else_result_target, else_assigned_value);
      else_block = bbl_aexp(else_block, else_result_store);
    }
    after_block = bbl_beg(else_block);
    set_jump_target(then_end_block, after_block);
    *block_slot = continuation_block;
    if ( via_pointer )
      return make_indirection(result_temporary);
    else
      return result_temporary;
  }
}
