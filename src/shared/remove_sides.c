#include "compiler_abi.h"
#include "expression_operands.h"
#include "type_queries.h"
#include "record_copy.h"
#include "symbol_kinds.h"
#include "expression_evaluation.h"
#include "expression_splitting.h"
#include "options_file.h"
#include "compiler_operators.h"

int lib_printf(const char *const Format, ...);
extern char str_remove_sides[];
int dump_expression_node(int);
SdsExpression *backend_copy_expression_node(const void *);
int has_side_effects(int);
int make_temporary(SdsTypeHeader *type_header);
int header_is_scalar(SdsTypeHeader *type_header);
int derivation_has_kind8(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_remove_sides_ecalli_agg[];
extern char str_remove_sides_ecalli_other[];
extern char str_remove_sides_unknown_op[];
extern char str_remove_sides_unexpected_side[];
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
int type_fits_register(SdsTypeHeader *type_header);
int is_simple_address(int);
int same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
int is_foldable_leaf(int);
int make_node(char opcode, int left_word, int right_word, int result_type);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int backend_type_class(SdsTypeHeader *type_header);
SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path);
int remove_sides(SdsExpression *tree_node, SdsExpression **side_effects, int parent_opcode,
                 SdsExpression **assigned_slot)
{
  int result_type_class;
  SdsExpression *memory_temporary_copy;
  SdsExpression *comma_left_copy;
  SdsExpression *operand_temporary_copy;
  SdsExpression *operand_saved;
  SdsExpression *operand_with_effects;
  SdsExpression *result_temporary_copy;
  SdsExpression *result_saved;
  SdsExpression *void_call_copy;
  SdsExpression *scalar_temporary_copy;
  SdsExpression *left_copy;
  SdsExpression *else_converted;
  SdsExpression *right_copy;
  SdsExpression *right_tail_copy;
  SdsExpression *left_copy_for_address;
  SdsExpression *left_copy_converted;
  SdsExpression *address_temporary_copy;
  SdsExpression *assignment_node_copy;
  SdsExpression *node_copy_for_effects;
  SdsExpression *node_copy_for_result;
  SdsExpression *comma_head_copy;
  SdsExpression *test_temporary_copy;
  SdsExpression *test_saved;
  SdsExpression *not_temporary_copy;
  SdsExpression *not_saved;
  SdsExpression *then_temporary_copy;
  SdsExpression *then_saved;
  SdsExpression *then_result_copy;
  SdsExpression *else_temporary_copy;
  SdsExpression *else_saved;
  SdsExpression *else_result_copy;
  SdsExpression *result_value_copy;
  SdsExpression *test_value;
  SdsExpression *not_value;
  SdsExpression *then_value;
  SdsExpression *else_value;
  SdsExpression *memory_call_copy;
  SdsExpression *operand_effects;
  SdsExpression *result_temporary_value;
  SdsExpression *void_call_effects;
  SdsExpression *scalar_call_copy;
  SdsExpression *then_converted;
  SdsTypeHeader *right_conversion_type;
  SdsTypeHeader *tail_conversion_type;
  SdsExpression *address_value;
  SdsExpression *pending_effects;
  SdsExpression *result_value_operand;
  SdsExpression *comma_head_effects_value;
  SdsExpression *test_effects;
  SdsExpression *not_effects;
  SdsExpression *then_effects;
  SdsExpression *else_effects;
  SdsTypeHeader else_type;
  SdsTypeHeader then_type;
  SdsTypeHeader not_test_type;
  unsigned int test_sense;
  SdsTypeHeader test_type;
  SdsExpression *branch_operand;
  SdsExpression *branch_side_effects;
  SdsExpression *branch_temporary;
  int right_changed;
  SdsExpression *comma_head;
  int comma_head_changed;
  SdsExpression *comma_head_effects;
  SdsExpression *comma_head_rebuilt;
  int address_symbol;
  SdsTypeHeader address_type;
  SdsExpression *address_operand;
  SdsExpression *temporary_store_copy;
  SdsTypeHeader temporary_type;
  SdsExpression *temporary_load_copy;
  SdsTypeHeader assignment_result_type;
  SdsExpression *right_comma_tail;
  SdsTypeHeader target_type;
  SdsTypeHeader left_type;
  SdsExpression *rebuilt_assignment;
  unsigned int assignment_type[2];
  SdsExpression *comma_tail;
  SdsExpression *assignment_copy;
  unsigned int right_type[2];
  int assignment_changed;
  SdsExpression *assignment_side_effects;
  SdsExpression *first;
  int right_opcode;
  SdsExpression *result_value;
  SdsTypeHeader assignment_value_type;
  SdsExpression *second;
  SdsExpression *scalar_side_effects;
  int scalar_changed;
  SdsExpression *scalar_temporary;
  SdsExpression *void_call_side_effects;
  SdsTypeHeader type_header;
  SdsExpression *operand_node;
  SdsExpression *operand_value;
  SdsTypeHeader operand_type;
  SdsExpression *comma_left;
  SdsExpression *memory_temporary;
  SdsExpression *call_target;
  SdsTypeHeader destination;
  SdsTypeHeader source;
  int requires_nonregister_path;
  SdsExpression *left_side_effects;
  SdsExpression *operand_side_effects;
  SdsExpression *operand;
  SdsExpression *rebuilt_node;
  SdsExpression *value_temporary;
  int tree_opcode;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_remove_sides);
    dump_expression_node((int)tree_node);
  }
  if ( tree_node->effects_before_value )
  {
    if ( *side_effects )
      *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, tree_node->effects_before_value);
    else
      *side_effects = tree_node->effects_before_value;
    tree_node->effects_before_value = 0;
  }
  tree_opcode = tree_node->opcode;
  if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_CALL) == 0 )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) != 0 )
    {
      if ( tree_opcode != EXPR_INLINE_CALL_RESULT )
        return remove_sides(tree_node->left_operand, side_effects, EXPR_VOID, 0) && eval_en(tree_node);
      operand_node = tree_node->left_operand;
      eval_en(operand_node);
      copy_type_header(&type_header, tree_node);
      if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
      {
        operand_node->flags |= EXPR_SAVED_ADDRESS_CONVERSION;
        operand_node->saved_type_class = tree_node->saved_type_class;
      }
      copy_type_header(operand_node, &type_header);
      copy_expression_record(tree_node, operand_node);
      if ( header_is_void(&type_header) || !has_side_effects((int)tree_node) )
      {
        void_call_side_effects = 0;
        remove_sides(tree_node, &void_call_side_effects, EXPR_VOID, 0);
        if ( void_call_side_effects )
        {
          void_call_effects = void_call_side_effects;
          void_call_copy = backend_copy_expression_node(tree_node);
          operand_node = make_comma_expression(EXPR_COMMA, void_call_copy, void_call_effects);
          copy_expression_record(tree_node, operand_node);
        }
        return 1;
      }
      if ( header_is_scalar(&type_header) || compiler_options.dialect && derivation_has_kind8(&type_header) )
      {
        scalar_side_effects = 0;
        scalar_changed = remove_sides(tree_node, &scalar_side_effects, EXPR_VOID, 0);
        scalar_temporary = (SdsExpression *)make_temporary(&type_header);
        scalar_call_copy = backend_copy_expression_node(tree_node);
        scalar_temporary_copy = copy_expression_tree(scalar_temporary);
        operand_node = make_assignment(EXPR_ASSIGN, scalar_temporary_copy, scalar_call_copy);
        if ( scalar_side_effects )
          operand_node = make_comma_expression(EXPR_COMMA, operand_node, scalar_side_effects);
        operand_node = make_comma_expression(EXPR_COMMA, operand_node, scalar_temporary);
        copy_expression_record(tree_node, operand_node);
        return scalar_changed;
      }
      if ( type_is_aggregate_or_function(&type_header) )
        ccm_template_error(str_remove_sides_ecalli_agg);
      else
        ccm_template_error(str_remove_sides_ecalli_other);
    }
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY) == 0 )
    {
      if ( tree_opcode != EXPR_CONDITIONAL && tree_opcode != EXPR_CONDITIONAL_EFFECTS )
        return ccm_template_error(str_remove_sides_unknown_op);
      branch_side_effects = 0;
      branch_operand = tree_node->left_operand;
      if ( branch_operand->opcode == EXPR_LOGICAL_NOT )
      {
        test_sense = branch_operand->flags_or_third;
        if ( branch_operand->effects_before_value )
          ccm_template_error(str_remove_sides_unexpected_side);
        branch_operand = branch_operand->left_operand;
        remove_sides(branch_operand, &branch_side_effects, EXPR_VOID, 0);
        if ( branch_side_effects )
        {
          copy_type_header(&not_test_type, branch_operand);
          branch_temporary = (SdsExpression *)make_temporary(&not_test_type);
          not_effects = branch_side_effects;
          not_value = branch_operand;
          not_temporary_copy = copy_expression_tree(branch_temporary);
          not_saved = make_assignment(EXPR_ASSIGN, not_temporary_copy, not_value);
          branch_operand = make_comma_expression(EXPR_COMMA, not_saved, not_effects);
          branch_operand = make_comma_expression(EXPR_COMMA, branch_operand, branch_temporary);
        }
        branch_operand = make_logical_not(branch_operand);
        if ( !test_sense )
          branch_operand = make_logical_not(branch_operand);
      }
      else
      {
        remove_sides(branch_operand, &branch_side_effects, EXPR_VOID, 0);
        if ( branch_side_effects )
        {
          copy_type_header(&test_type, branch_operand);
          branch_temporary = (SdsExpression *)make_temporary(&test_type);
          test_effects = branch_side_effects;
          test_value = branch_operand;
          test_temporary_copy = copy_expression_tree(branch_temporary);
          test_saved = make_assignment(EXPR_ASSIGN, test_temporary_copy, test_value);
          branch_operand = make_comma_expression(EXPR_COMMA, test_saved, test_effects);
          branch_operand = make_comma_expression(EXPR_COMMA, branch_operand, branch_temporary);
        }
      }
      tree_node->left_operand = branch_operand;
      branch_temporary = 0;
      branch_operand = tree_node->right_operand;
      if ( branch_operand )
      {
        branch_side_effects = 0;
        remove_sides(branch_operand, &branch_side_effects, EXPR_VOID, 0);
        if ( branch_side_effects )
        {
          copy_type_header(&then_type, branch_operand);
          branch_temporary = (SdsExpression *)make_temporary(&then_type);
          then_effects = branch_side_effects;
          then_value = branch_operand;
          then_temporary_copy = copy_expression_tree(branch_temporary);
          then_saved = make_assignment(EXPR_ASSIGN, then_temporary_copy, then_value);
          branch_operand = make_comma_expression(EXPR_COMMA, then_saved, then_effects);
          then_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = make_comma_expression(EXPR_COMMA, branch_operand, then_result_copy);
        }
        tree_node->right_operand = branch_operand;
      }
      branch_operand = tree_node->third_operand;
      if ( branch_operand )
      {
        branch_side_effects = 0;
        remove_sides(branch_operand, &branch_side_effects, EXPR_VOID, 0);
        if ( branch_side_effects )
        {
          copy_type_header(&else_type, branch_operand);
          if ( branch_temporary )
            copy_type_header(branch_temporary, &else_type);
          else
            branch_temporary = (SdsExpression *)make_temporary(&else_type);
          else_effects = branch_side_effects;
          else_value = branch_operand;
          else_temporary_copy = copy_expression_tree(branch_temporary);
          else_saved = make_assignment(EXPR_ASSIGN, else_temporary_copy, else_value);
          branch_operand = make_comma_expression(EXPR_COMMA, else_saved, else_effects);
          else_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = make_comma_expression(EXPR_COMMA, branch_operand, else_result_copy);
        }
        tree_node->third_operand = branch_operand;
      }
      return 0;
    }
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 )
    {
      if ( tree_opcode == EXPR_COMMA )
      {
        comma_head_effects = 0;
        comma_head_changed = remove_sides(tree_node->left_operand, &comma_head_effects, EXPR_VOID, 0);
        if ( comma_head_effects )
        {
          comma_head = tree_node->left_operand;
          comma_head_effects_value = comma_head_effects;
          comma_head_copy = backend_copy_expression_node(comma_head);
          comma_head_rebuilt = make_comma_expression(EXPR_COMMA, comma_head_copy, comma_head_effects_value);
          copy_expression_record(comma_head, comma_head_rebuilt);
          comma_head_changed = 1;
        }
        return remove_sides(tree_node->right_operand, side_effects, EXPR_VOID, 0) | comma_head_changed && eval_en(tree_node);
      }
      else
      {
        right_changed = remove_sides(tree_node->right_operand, side_effects, EXPR_VOID, 0);
        return remove_sides(tree_node->left_operand, side_effects, EXPR_VOID, 0) | right_changed && eval_en(tree_node);
      }
    }
    assignment_side_effects = 0;
    second = tree_node->right_operand;
    first = tree_node->left_operand;
    assignment_changed = remove_sides(second, &assignment_side_effects, tree_opcode, &first);
    assignment_changed |= remove_sides(first, &assignment_side_effects, EXPR_VOID, 0);
    if ( assignment_changed )
    {
      assignment_changed = eval_en(tree_node);
      tree_node->effects_before_value = assignment_side_effects;
      return assignment_changed | remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
    }
    second = tree_node->right_operand;
    right_opcode = second->opcode;
    first = tree_node->left_operand;
    if ( right_opcode == EXPR_COMMA )
    {
      copy_type_header(assignment_type, tree_node);
      copy_type_header(right_type, second);
      comma_tail = second->right_operand;
      copy_type_header(comma_tail, right_type);
      assignment_copy = backend_copy_expression_node(tree_node);
      assignment_copy->right_operand = comma_tail;
      if ( assignment_side_effects )
      {
        if ( *side_effects )
          *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, assignment_side_effects);
        else
          *side_effects = assignment_side_effects;
      }
      second->right_operand = assignment_copy;
      copy_type_header(second, assignment_type);
      copy_expression_record(tree_node, second);
      return remove_sides(comma_tail, side_effects, parent_opcode, assigned_slot);
    }
    if ( (right_opcode == EXPR_CONDITIONAL || right_opcode == EXPR_CONDITIONAL_EFFECTS) && tree_opcode != EXPR_DIVIDE_ASSIGN && tree_opcode != EXPR_REMAINDER_ASSIGN )
    {
      if ( is_simple_address((int)first) )
      {
        copy_type_header(&assignment_value_type, tree_node);
        if ( type_fits_register(&assignment_value_type) )
        {
          copy_type_header(&left_type, first);
          copy_type_header(&target_type, second);
          then_converted = backend_convert_expression_type(second->right_operand, &target_type);
          left_copy = copy_expression_tree(first);
          rebuilt_assignment = make_assignment(tree_opcode, left_copy, then_converted);
          second->right_operand = rebuilt_assignment;
          else_converted = backend_convert_expression_type(second->third_operand, &target_type);
          rebuilt_assignment = make_assignment(tree_opcode, first, else_converted);
          second->third_operand = rebuilt_assignment;
          rebuilt_assignment = backend_convert_expression_type(second, &left_type);
          if ( assignment_side_effects )
          {
            if ( *side_effects )
              *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, assignment_side_effects);
            else
              *side_effects = assignment_side_effects;
          }
          copy_expression_record(tree_node, rebuilt_assignment);
          return 0;
        }
      }
    }
    if ( tree_opcode == EXPR_ASSIGN && is_foldable_leaf((int)second) && !header_is_bit_field(&tree_node->type_header) )
    {
      if ( same_type_class(&first->type_header, &second->type_header) )
      {
        result_value = copy_expression_tree(second);
      }
      else
      {
        right_conversion_type = &first->type_header;
        right_copy = copy_expression_tree(second);
        result_value = backend_convert_expression_type(right_copy, right_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(&result_value->type_header, &tree_node->type_header) )
        goto finish_assignment_value;
      if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) == 0 )
      {
        result_value = backend_convert_expression_type(result_value, &tree_node->type_header);
        goto finish_assignment_value;
      }
    }
    else
    {
      if ( tree_opcode != EXPR_ASSIGN
        || header_is_bit_field(&tree_node->type_header)
        || second->opcode != EXPR_COMMA
        || !is_foldable_leaf((int)second->right_operand) )
      {
        copy_type_header(&assignment_result_type, tree_node);
        if ( is_simple_address((int)first) )
        {
          if ( same_type_class(&first->type_header, &assignment_result_type) )
          {
            if ( assignment_side_effects || !compiler_options.save_postfix_results_in_temporaries )
              result_value = copy_expression_tree(first);
            else
              result_value = 0;
          }
          else if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
          {
            left_copy_for_address = copy_expression_tree(first);
            result_value = convert_for_address(left_copy_for_address, &assignment_result_type);
          }
          else
          {
            left_copy_converted = copy_expression_tree(first);
            result_value = backend_convert_expression_type(left_copy_converted, &assignment_result_type);
          }
        }
        else if ( tree_opcode == EXPR_ASSIGN )
        {
          if ( parent_opcode == EXPR_VOID )
          {
            if ( assignment_side_effects )
            {
              if ( *side_effects )
                *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, assignment_side_effects);
              else
                *side_effects = assignment_side_effects;
            }
            return 0;
          }
          copy_type_header(&temporary_type, tree_node);
          result_value = (SdsExpression *)make_temporary(&temporary_type);
          temporary_store_copy = copy_expression_tree(result_value);
          copy_type_header(temporary_store_copy, second);
          second = make_assignment(EXPR_ASSIGN, temporary_store_copy, second);
          copy_type_header(&temporary_type, first);
          temporary_load_copy = copy_expression_tree(result_value);
          copy_type_header(temporary_load_copy, first);
          first = make_assignment(EXPR_ASSIGN, first, temporary_load_copy);
          first = make_comma_expression(EXPR_COMMA, second, first);
          copy_expression_record(tree_node, first);
        }
        else
        {
          if ( !assignment_side_effects )
            return assignment_changed;
          address_operand = first->left_operand;
          if ( address_operand->opcode == EXPR_VARIABLE )
          {
            address_symbol = address_operand->value_or_left;
            ((SdsSymbol *)address_symbol)->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
            ((SdsSymbol *)address_symbol)->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
          }
          copy_type_header(&address_type, address_operand);
          result_value = (SdsExpression *)make_temporary(&address_type);
          address_value = address_operand;
          address_temporary_copy = copy_expression_tree(result_value);
          address_operand = make_assignment(EXPR_ASSIGN, address_temporary_copy, address_value);
          assignment_node_copy = backend_copy_expression_node(tree_node);
          address_operand = make_comma_expression(EXPR_COMMA, address_operand, assignment_node_copy);
          copy_expression_record(tree_node, address_operand);
          first->left_operand = result_value;
          copy_type_header(&address_type, tree_node);
          result_value = copy_expression_tree(first);
          if ( !same_type_class(&address_type, &result_value->type_header) )
          {
            if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
              result_value = convert_for_address(result_value, &address_type);
            else
              result_value = backend_convert_expression_type(result_value, &address_type);
          }
        }
finish_assignment_value:
        if ( tree_node )
        {
          if ( assignment_side_effects )
          {
            pending_effects = assignment_side_effects;
            node_copy_for_effects = backend_copy_expression_node(tree_node);
            assignment_side_effects = make_comma_expression(EXPR_COMMA, node_copy_for_effects, pending_effects);
            copy_expression_record(tree_node, assignment_side_effects);
          }
        }
        else
        {
          copy_expression_record(0, assignment_side_effects);
        }
        if ( tree_node )
        {
          if ( result_value )
          {
            result_value_operand = result_value;
            node_copy_for_result = backend_copy_expression_node(tree_node);
            result_value = make_comma_expression(EXPR_COMMA, node_copy_for_result, result_value_operand);
            copy_expression_record(tree_node, result_value);
          }
        }
        else
        {
          copy_expression_record(0, result_value);
        }
        return assignment_changed;
      }
      right_comma_tail = second->right_operand;
      if ( same_type_class(&first->type_header, &right_comma_tail->type_header) )
      {
        result_value = copy_expression_tree(right_comma_tail);
      }
      else
      {
        tail_conversion_type = &first->type_header;
        right_tail_copy = copy_expression_tree(right_comma_tail);
        result_value = backend_convert_expression_type(right_tail_copy, tail_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(&result_value->type_header, &tree_node->type_header) )
        goto finish_assignment_value;
      if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) == 0 )
      {
        result_value = backend_convert_expression_type(result_value, &tree_node->type_header);
        goto finish_assignment_value;
      }
    }
    result_value = convert_for_address(result_value, &tree_node->type_header);
    goto finish_assignment_value;
  }
  if ( parent_opcode != EXPR_ASSIGN || !assigned_slot || (*assigned_slot)->opcode != EXPR_INDIRECTION )
  {
    call_target = tree_opcode == EXPR_CALL_NO_ARGUMENTS ? tree_node->left_operand : tree_node->right_operand;
    copy_type_header(&source, call_target);
    ccm_header_base_step(&source, &destination);
    if ( !header_is_void(&destination) )
    {
      result_type_class = backend_type_class(&destination);
      backend_select_result_rule(result_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        if ( tree_opcode != EXPR_CALL_WITH_RESULT_ADDRESS )
        {
          memory_temporary = (SdsExpression *)make_temporary(&destination);
          memory_call_copy = backend_copy_expression_node(tree_node);
          memory_temporary_copy = copy_expression_tree(memory_temporary);
          rebuilt_node = make_assignment(EXPR_ASSIGN, memory_temporary_copy, memory_call_copy);
          copy_expression_record(tree_node, rebuilt_node);
          return remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
        }
      }
    }
  }
  operand_side_effects = 0;
  left_side_effects = 0;
  if ( tree_opcode == EXPR_CALL_WITH_ARGUMENTS )
  {
    comma_left = tree_node->left_operand;
    remove_sides(comma_left, &left_side_effects, EXPR_VOID, 0);
    if ( left_side_effects )
    {
      comma_left_copy = backend_copy_expression_node(comma_left);
      rebuilt_node = (SdsExpression *)make_node(EXPR_COMMA, (int)comma_left_copy,
                                               (int)left_side_effects, (int)&left_side_effects->type_header);
      copy_expression_record(comma_left, rebuilt_node);
    }
    operand = tree_node->right_operand;
    remove_sides(operand, &operand_side_effects, EXPR_VOID, 0);
    if ( !operand_side_effects && !left_side_effects )
      return 0;
  }
  else
  {
    operand = tree_node->left_operand;
    remove_sides(operand, &operand_side_effects, EXPR_VOID, 0);
    if ( !operand_side_effects )
      return 0;
  }
  if ( operand_side_effects )
  {
    operand_value = operand->left_operand;
    copy_type_header(&operand_type, operand_value);
    value_temporary = (SdsExpression *)make_temporary(&operand_type);
    operand_effects = operand_side_effects;
    operand_temporary_copy = copy_expression_tree(value_temporary);
    operand_saved = make_assignment(EXPR_ASSIGN, operand_temporary_copy, operand_value);
    operand_with_effects = make_comma_expression(EXPR_COMMA, operand_saved, operand_effects);
    operand_value = make_comma_expression(EXPR_COMMA, operand_with_effects, value_temporary);
    operand->left_operand = (SdsDerivationEntry *)operand_value;
  }
  if ( tree_opcode == EXPR_CALL_WITH_ARGUMENTS )
    tree_node->right_operand = operand;
  else
    tree_node->left_operand = operand;
  if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 && !header_is_void(&tree_node->type_header) )
  {
    value_temporary = (SdsExpression *)make_temporary(&tree_node->type_header);
    result_temporary_value = value_temporary;
    result_value_copy = backend_copy_expression_node(tree_node);
    result_temporary_copy = copy_expression_tree(value_temporary);
    result_saved = make_assignment(EXPR_ASSIGN, result_temporary_copy, result_value_copy);
    rebuilt_node = make_comma_expression(EXPR_COMMA, result_saved, result_temporary_value);
    copy_expression_record(tree_node, rebuilt_node);
  }
  return 0;
}
