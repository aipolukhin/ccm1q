#include "compiler_abi.h"
#include "fold_analysis.h"
#include "driver_diagnostics.h"
#include "instruction_rules.h"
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
int derivation_has_kind8(SdsTypeHeader *type_header);
extern char str_remove_sides_ecalli_agg[];
extern char str_remove_sides_ecalli_other[];
extern char str_remove_sides_unknown_op[];
extern char str_remove_sides_unexpected_side[];
int type_fits_register(SdsTypeHeader *type_header);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
/* Evaluate the value once, perform the deferred effects, then use that value. */
static SdsExpression *save_value_before_effects(SdsExpression *value, SdsExpression *effects,
                                               SdsExpression **temporary, int copy_result)
{
  SdsTypeHeader type;
  SdsExpression *saved;
  SdsExpression *sequence;
  SdsExpression *result;

  copy_type_header(&type, &value->type_header);
  if (*temporary)
    copy_type_header(&(*temporary)->type_header, &type);
  else
    *temporary = make_temporary(&type);
  saved = make_assignment(EXPR_ASSIGN, copy_expression_tree(*temporary), value);
  sequence = make_comma_expression(EXPR_COMMA, saved, effects);
  result = copy_result ? copy_expression_tree(*temporary) : *temporary;
  return make_comma_expression(EXPR_COMMA, sequence, result);
}

static SdsExpression *isolate_branch_test_effects(SdsExpression *test)
{
  SdsExpression *effects = 0;
  SdsExpression *temporary = 0;
  unsigned int test_sense;

  if (test->opcode == EXPR_LOGICAL_NOT) {
    test_sense = test->logical_not_options;
    if (test->effects_before_value)
      report_internal_error(str_remove_sides_unexpected_side);
    test = test->left_operand;
    remove_sides(test, &effects, EXPR_VOID, 0);
    if (effects)
      test = save_value_before_effects(test, effects, &temporary, 0);
    test = make_logical_not(test);
    if (!test_sense)
      test = make_logical_not(test);
  } else {
    remove_sides(test, &effects, EXPR_VOID, 0);
    if (effects)
      test = save_value_before_effects(test, effects, &temporary, 0);
  }
  return test;
}

static SdsExpression *isolate_branch_value_effects(SdsExpression *arm, SdsExpression **temporary)
{
  SdsExpression *effects = 0;

  if (!arm)
    return 0;
  remove_sides(arm, &effects, EXPR_VOID, 0);
  if (!effects)
    return arm;
  return save_value_before_effects(arm, effects, temporary, 1);
}

static int isolate_conditional_effects(SdsExpression *tree, int opcode)
{
  SdsExpression *temporary = 0;

  if (opcode != EXPR_CONDITIONAL && opcode != EXPR_CONDITIONAL_EFFECTS)
    report_internal_error(str_remove_sides_unknown_op);
  tree->left_operand = isolate_branch_test_effects(tree->left_operand);
  tree->right_operand = isolate_branch_value_effects(tree->right_operand, &temporary);
  tree->third_operand = isolate_branch_value_effects(tree->third_operand, &temporary);
  return 0;
}

static int finish_assignment_effects(SdsExpression *tree, SdsExpression *effects,
                                      SdsExpression *result, int changed)
{
  SdsExpression *value;
  SdsExpression *sequence;

  if (effects) {
    value = backend_copy_expression_node(tree);
    sequence = make_comma_expression(EXPR_COMMA, value, effects);
    copy_expression_record(tree, sequence);
  }
  if (result) {
    value = backend_copy_expression_node(tree);
    sequence = make_comma_expression(EXPR_COMMA, value, result);
    copy_expression_record(tree, sequence);
  }
  return changed;
}

/* Return the value the assignment stores, converted to its expression type. */
static SdsExpression *copy_assignment_result(SdsExpression *tree, SdsExpression *target,
                                             SdsExpression *stored_value)
{
  SdsExpression *value;
  int same_class = same_type_class(&target->type_header, &stored_value->type_header);

  value = copy_expression_tree(stored_value);
  if (!same_class)
    value = backend_convert_expression_type(value, &target->type_header);
  if (same_type_class(&value->type_header, &tree->type_header))
    return value;
  if (tree->flags & EXPR_SAVED_ADDRESS_CONVERSION)
    return convert_for_address(value, &tree->type_header);
  return backend_convert_expression_type(value, &tree->type_header);
}

/* Inline-call wrappers own the copied result type and deferred effects. */
static int isolate_inline_call_effects(SdsExpression *tree_node)
{
  SdsExpression *void_call_copy;
  SdsExpression *scalar_temporary_copy;
  SdsExpression *void_call_effects;
  SdsExpression *scalar_call_copy;
  SdsExpression *scalar_side_effects;
  int scalar_changed;
  SdsExpression *scalar_temporary;
  SdsExpression *void_call_side_effects;
  SdsTypeHeader type_header;
  SdsExpression *operand_node;

  operand_node = tree_node->left_operand;
  eval_en(operand_node);
  copy_type_header(&type_header, &tree_node->type_header);
  if ( (tree_node->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
  {
    operand_node->flags |= EXPR_SAVED_ADDRESS_CONVERSION;
    operand_node->saved_type_class = tree_node->saved_type_class;
  }
  copy_type_header(&operand_node->type_header, &type_header);
  copy_expression_record(tree_node, operand_node);
  if ( header_is_void(&type_header) || !has_side_effects(tree_node) )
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
    scalar_temporary = make_temporary(&type_header);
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
    report_internal_error(str_remove_sides_ecalli_agg);
  else
    report_internal_error(str_remove_sides_ecalli_other);
}

/* Keep the left side of a comma inside the comma expression. */
static int remove_binary_operand_effects(SdsExpression *tree_node, SdsExpression **side_effects, int tree_opcode)
{
  SdsExpression *comma_head_copy;
  SdsExpression *comma_head_effects_value;
  int right_changed;
  SdsExpression *comma_head;
  int comma_head_changed;
  SdsExpression *comma_head_effects;
  SdsExpression *comma_head_rebuilt;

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

/* Rewrite the store before selecting the value that survives its effects. */
static int isolate_assignment_effects(SdsExpression *tree_node, SdsExpression **side_effects,
                                      int tree_opcode, int parent_opcode, SdsExpression **assigned_slot)
{
  SdsExpression *left_copy;
  SdsExpression *else_converted;
  SdsExpression *left_copy_for_address;
  SdsExpression *left_copy_converted;
  SdsExpression *address_temporary_copy;
  SdsExpression *assignment_node_copy;
  SdsExpression *then_converted;
  SdsExpression *address_value;
  SdsSymbol *address_symbol;
  SdsTypeHeader address_type;
  SdsExpression *address_operand;
  SdsExpression *temporary_store_copy;
  SdsTypeHeader temporary_type;
  SdsExpression *temporary_load_copy;
  SdsTypeHeader assignment_result_type;
  SdsTypeHeader target_type;
  SdsTypeHeader left_type;
  SdsExpression *rebuilt_assignment;
  SdsTypeHeader assignment_type;
  SdsExpression *comma_tail;
  SdsExpression *assignment_copy;
  SdsTypeHeader right_type;
  int assignment_changed;
  SdsExpression *assignment_side_effects;
  SdsExpression *first;
  int right_opcode;
  SdsExpression *result_value;
  SdsTypeHeader assignment_value_type;
  SdsExpression *second;
  SdsTypeHeader type_header;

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
    copy_type_header(&assignment_type, &tree_node->type_header);
    copy_type_header(&right_type, &second->type_header);
    comma_tail = second->right_operand;
    copy_type_header(&comma_tail->type_header, &right_type);
    assignment_copy = backend_copy_expression_node(tree_node);
    assignment_copy->right_operand = comma_tail;
    append_expression_sequence(side_effects, assignment_side_effects);
    second->right_operand = assignment_copy;
    copy_type_header(&second->type_header, &assignment_type);
    copy_expression_record(tree_node, second);
    return remove_sides(comma_tail, side_effects, parent_opcode, assigned_slot);
  }
  if ( (right_opcode == EXPR_CONDITIONAL || right_opcode == EXPR_CONDITIONAL_EFFECTS) && tree_opcode != EXPR_DIVIDE_ASSIGN && tree_opcode != EXPR_REMAINDER_ASSIGN )
  {
    if ( is_simple_address(first) )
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
        append_expression_sequence(side_effects, assignment_side_effects);
        copy_expression_record(tree_node, rebuilt_assignment);
        return 0;
      }
    }
  }
  if ( tree_opcode == EXPR_ASSIGN && is_foldable_leaf(second) && !header_is_bit_field(&tree_node->type_header) )
  {
    result_value = copy_assignment_result(tree_node, first, second);
    return finish_assignment_effects(tree_node, assignment_side_effects, result_value, 1);
  }

  if ( tree_opcode != EXPR_ASSIGN
    || header_is_bit_field(&tree_node->type_header)
    || second->opcode != EXPR_COMMA
    || !is_foldable_leaf(second->right_operand) )
  {
    copy_type_header(&assignment_result_type, &tree_node->type_header);
    if ( is_simple_address(first) )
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
        append_expression_sequence(side_effects, assignment_side_effects);
        return 0;
      }
      copy_type_header(&temporary_type, &tree_node->type_header);
      result_value = make_temporary(&temporary_type);
      temporary_store_copy = copy_expression_tree(result_value);
      copy_type_header(&temporary_store_copy->type_header, &second->type_header);
      second = make_assignment(EXPR_ASSIGN, temporary_store_copy, second);
      copy_type_header(&temporary_type, &first->type_header);
      temporary_load_copy = copy_expression_tree(result_value);
      copy_type_header(&temporary_load_copy->type_header, &first->type_header);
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
        address_symbol = address_operand->symbol;
        address_symbol->flags &= ~SDS_SYMBOL_PREFER_REGISTER;
        address_symbol->flags |= SDS_SYMBOL_ADDRESS_TAKEN;
      }
      copy_type_header(&address_type, address_operand);
      result_value = make_temporary(&address_type);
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
    return finish_assignment_effects(tree_node, assignment_side_effects, result_value, assignment_changed);
  }

  result_value = copy_assignment_result(tree_node, first, second->right_operand);
  return finish_assignment_effects(tree_node, assignment_side_effects, result_value, 1);
}

/* Isolate the callee and argument effects before saving a call result. */
static int isolate_call_effects(SdsExpression *tree_node, SdsExpression **side_effects,
                                int tree_opcode, int parent_opcode, SdsExpression **assigned_slot)
{
  int result_type_class;
  SdsExpression *memory_temporary_copy;
  SdsExpression *comma_left_copy;
  SdsExpression *result_temporary_copy;
  SdsExpression *result_saved;
  SdsExpression *result_value_copy;
  SdsExpression *memory_call_copy;
  SdsExpression *result_temporary_value;
  SdsTypeHeader type_header;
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
          memory_temporary = make_temporary(&destination);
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
      rebuilt_node = make_binary_node(EXPR_COMMA, comma_left_copy,
                                               left_side_effects, &left_side_effects->type_header);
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
    value_temporary = 0;
    operand->left_operand = save_value_before_effects(operand->left_operand, operand_side_effects,
                                                      &value_temporary, 0);
  }
  if ( tree_opcode == EXPR_CALL_WITH_ARGUMENTS )
    tree_node->right_operand = operand;
  else
    tree_node->left_operand = operand;
  if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 && !header_is_void(&tree_node->type_header) )
  {
    value_temporary = make_temporary(&tree_node->type_header);
    result_temporary_value = value_temporary;
    result_value_copy = backend_copy_expression_node(tree_node);
    result_temporary_copy = copy_expression_tree(value_temporary);
    result_saved = make_assignment(EXPR_ASSIGN, result_temporary_copy, result_value_copy);
    rebuilt_node = make_comma_expression(EXPR_COMMA, result_saved, result_temporary_value);
    copy_expression_record(tree_node, rebuilt_node);
  }
  return 0;
}

int remove_sides(SdsExpression *tree_node, SdsExpression **side_effects, int parent_opcode,
                 SdsExpression **assigned_slot)
{
  int tree_opcode;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_remove_sides);
    dump_expression_node((int)tree_node);
  }
  append_expression_sequence(side_effects, tree_node->effects_before_value);
  tree_node->effects_before_value = 0;
  tree_opcode = tree_node->opcode;
  if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;

  if (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_CALL)
    return isolate_call_effects(tree_node, side_effects, tree_opcode, parent_opcode, assigned_slot);
  if (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) {
    if (tree_opcode == EXPR_INLINE_CALL_RESULT)
      return isolate_inline_call_effects(tree_node);
    return remove_sides(tree_node->left_operand, side_effects, EXPR_VOID, 0) && eval_en(tree_node);
  }
  if (!(backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY))
    return isolate_conditional_effects(tree_node, tree_opcode);
  if (!(backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_ASSIGNMENT))
    return remove_binary_operand_effects(tree_node, side_effects, tree_opcode);
  return isolate_assignment_effects(tree_node, side_effects, tree_opcode, parent_opcode, assigned_slot);
}
