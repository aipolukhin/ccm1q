#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl bbl_split(int, int);
extern int __cdecl bbl_aexp(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_void(unsigned char *);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern int __cdecl bbl_ebcc(int, int, unsigned int *);
extern int __cdecl bbl_beg(int);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl make_address_node(SdsTypeHeader *source);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl ccm1q_record_existing(int);
extern void __cdecl set_jump_target(int, int);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
SdsExpression *__cdecl split_conditional_values(int *block_slot, int split_item, int tree_node, int parent_opcode, unsigned int *changed_flags);

SdsExpression *__cdecl split_conditional_values(int *block_slot, int split_item, int tree_node, int parent_opcode, unsigned int *changed_flags)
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
  unsigned int else_value_symbol;
  unsigned int else_copy_symbol;
  SdsExpression *else_copy_temporary;
  SdsExpression *else_copy_variable;
  SdsTypeHeader else_pointer_type;
  SdsExpression *else_result_copy;
  int else_needs_memory;
  unsigned int then_value_symbol;
  unsigned int then_copy_symbol;
  SdsExpression *then_copy_temporary;
  SdsExpression *then_copy_variable;
  int then_opcode;
  SdsTypeHeader pointer_type;
  int requires_nonregister_path;
  int test_branch_block;
  int then_block;
  SdsTypeHeader value_type;
  int else_block;
  int conditional_node;
  SdsExpression *else_value;
  SdsExpression *then_value;
  int after_block;
  int continuation_block;
  int then_end_block;
  SdsExpression *result_temporary;
  int via_pointer;
  unsigned int comma_type[2];
  unsigned int *comma_right;
  int comma_tail_block;
  int test_false_block;
  int tree_opcode;

  tree_opcode = (char)((const SdsExpression *)tree_node)->opcode;
  if ( tree_opcode == EXPR_COMMA )
  {
    *changed_flags |= 1u;
    comma_tail_block = bbl_split(*block_slot, split_item);
    bbl_aexp(*block_slot, *(unsigned int *)(tree_node + 28));
    *block_slot = comma_tail_block;
    copy_words8(comma_type, (unsigned int *)tree_node);
    comma_right = *(unsigned int **)(tree_node + 32);
    if ( !header_is_void(comma_type) )
      copy_words8(comma_right, comma_type);
    return split_conditional_values(block_slot, split_item, (int)comma_right, tree_opcode, changed_flags);
  }
  else if ( tree_opcode != EXPR_CONDITIONAL && tree_opcode != EXPR_CONDITIONAL_EFFECTS || parent_opcode == EXPR_VOID || parent_opcode == EXPR_PUSH_ARGUMENT )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
    {
      return (SdsExpression *)tree_node;
    }
    else if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) != 0 )
    {
      if ( tree_opcode != EXPR_PUSH_ARGUMENT || (*(unsigned short *)(tree_node + 8) & 0x40) == 0 )
        *(unsigned int *)(tree_node + 28) = split_conditional_values(block_slot, split_item, *(unsigned int *)(tree_node + 28), tree_opcode, changed_flags);
      return (SdsExpression *)tree_node;
    }
    else
    {
      if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY) != 0 )
      {
        *(unsigned int *)(tree_node + 28) = split_conditional_values(block_slot, split_item, *(unsigned int *)(tree_node + 28), tree_opcode, changed_flags);
        *(unsigned int *)(tree_node + 32) = split_conditional_values(block_slot, split_item, *(unsigned int *)(tree_node + 32), tree_opcode, changed_flags);
      }
      return (SdsExpression *)tree_node;
    }
  }
  else
  {
    *changed_flags |= 1u;
    continuation_block = bbl_split(*block_slot, split_item);
    conditional_node = tree_node;
    negated_test = make_logical_not(*(SdsExpression **)(tree_node + 28));
    test_branch_block = bbl_ebcc(*block_slot, (int)negated_test, &test_false_block);
    then_block = bbl_beg(test_false_block);
    then_value = *(SdsExpression **)(tree_node + 32);
    via_pointer = 0;
    if ( !then_value || header_is_void(then_value) )
    {
      result_temporary = 0;
      then_block = bbl_aexp(then_block, (int)then_value);
    }
    else
    {
      copy_words8(&value_type, then_value);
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
          copy_words8(then_value, &pointer_type);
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
              then_copy_symbol = then_copy_variable->value_or_left;
              *(unsigned int *)(then_copy_symbol + 8) &= ~0x800u;
              *(unsigned int *)(then_copy_symbol + 8) |= 0x400u;
            }
            copy_words8(then_copy_variable, &pointer_type);
            then_value = make_comma_expression(EXPR_COMMA, then_value, then_copy_variable);
          }
        }
        if ( then_value->opcode == EXPR_VARIABLE )
        {
          then_value_symbol = then_value->value_or_left;
          *(unsigned int *)(then_value_symbol + 8) &= ~0x800u;
          *(unsigned int *)(then_value_symbol + 8) |= 0x400u;
        }
        then_pointer_value = then_value;
        then_result_copy = copy_expression_tree(result_temporary);
        then_result_store = make_assignment(EXPR_ASSIGN, then_result_copy, then_pointer_value);
        then_block = bbl_aexp(then_block, (int)then_result_store);
      }
      else
      {
        result_temporary = make_temporary(&value_type);
        then_plain_value = then_value;
        then_plain_copy = copy_expression_tree(result_temporary);
        then_plain_store = make_assignment(EXPR_ASSIGN, then_plain_copy, then_plain_value);
        then_block = bbl_aexp(then_block, (int)then_plain_store);
      }
    }
    then_end_block = ccm1q_record_existing(then_block);
    else_block = bbl_beg(then_end_block);
    set_jump_target(test_branch_block, else_block);
    else_value = *(SdsExpression **)(tree_node + 36);
    if ( !else_value || header_is_void(else_value) )
    {
      else_block = bbl_aexp(else_block, (int)else_value);
    }
    else
    {
      copy_words8(&value_type, else_value);
      else_type_class = backend_type_class(&value_type);
      backend_select_result_rule(else_type_class, &else_needs_memory);
      if ( else_needs_memory )
      {
        via_pointer = 1;
        make_pointer_type(&value_type, &else_pointer_type);
        if ( !result_temporary )
          result_temporary = make_temporary(&else_pointer_type);
        else_result_copy = copy_expression_tree(result_temporary);
        copy_words8(else_result_copy, &else_pointer_type);
        if ( else_value->opcode == EXPR_INDIRECTION )
        {
          else_value = (SdsExpression *)else_value->value_or_left;
          copy_words8(else_value, &else_pointer_type);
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
            else_copy_symbol = else_copy_variable->value_or_left;
            *(unsigned int *)(else_copy_symbol + 8) &= ~0x800u;
            *(unsigned int *)(else_copy_symbol + 8) |= 0x400u;
          }
          copy_words8(else_copy_variable, &else_pointer_type);
          else_value = make_comma_expression(EXPR_COMMA, else_value, else_copy_variable);
        }
        if ( else_value->opcode == EXPR_VARIABLE )
        {
          else_value_symbol = else_value->value_or_left;
          *(unsigned int *)(else_value_symbol + 8) &= ~0x800u;
          *(unsigned int *)(else_value_symbol + 8) |= 0x400u;
        }
      }
      else
      {
        if ( !result_temporary )
          result_temporary = make_temporary(&value_type);
        else_result_copy = copy_expression_tree(result_temporary);
        copy_words8(else_result_copy, &value_type);
      }
      else_assigned_value = else_value;
      else_result_target = copy_expression_tree(else_result_copy);
      else_result_store = make_assignment(EXPR_ASSIGN, else_result_target, else_assigned_value);
      else_block = bbl_aexp(else_block, (int)else_result_store);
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
