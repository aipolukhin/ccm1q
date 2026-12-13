#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int lib_printf(const char *const Format, ...);
extern char str_remove_sides[];
extern int __cdecl dump_expression_node(int);
extern SdsExpression *__cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern int __cdecl eval_en(int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, const ccm1q_expression_view *source);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl has_side_effects(int);
extern int __cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *node);
extern int __cdecl header_is_scalar(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_remove_sides_ecalli_agg[];
extern char str_remove_sides_ecalli_other[];
extern int __cdecl type_base_code_scalar(unsigned char *);
extern char str_remove_sides_unknown_op[];
extern char str_remove_sides_unexpected_side[];
extern int __cdecl make_logical_not(unsigned char *);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl type_fits_register(SdsTypeHeader *type_header);
extern int __cdecl is_simple_address(int);
extern int __cdecl same_type_class(SdsTypeHeader *first, SdsTypeHeader *second);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl is_foldable_leaf(int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *__cdecl backend_select_result_rule(int type_class, int *requires_nonregister_path);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
int __cdecl remove_sides(SdsTypeHeader *tree_node, SdsExpression **side_effects, int parent_opcode, int assigned_slot);

int __cdecl remove_sides(SdsTypeHeader *tree_node, SdsExpression **side_effects, int parent_opcode, int assigned_slot)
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
  unsigned int *comma_left_effects;
  SdsExpression *result_value_copy;
  SdsExpression *test_value;
  SdsExpression *not_value;
  SdsExpression *then_value;
  SdsExpression *else_value;
  SdsExpression *memory_call_copy;
  unsigned char *operand_effects;
  unsigned char *result_temporary_value;
  unsigned char *void_call_effects;
  SdsExpression *scalar_call_copy;
  SdsExpression *then_converted;
  SdsTypeHeader *right_conversion_type;
  SdsTypeHeader *tail_conversion_type;
  SdsExpression *address_value;
  SdsExpression *pending_effects;
  SdsTypeHeader *result_value_operand;
  unsigned char *comma_head_effects_value;
  unsigned char *test_effects;
  unsigned char *not_effects;
  unsigned char *then_effects;
  unsigned char *else_effects;
  SdsTypeHeader else_type;
  SdsTypeHeader then_type;
  SdsTypeHeader not_test_type;
  unsigned int test_sense;
  SdsTypeHeader test_type;
  SdsDerivationEntry *branch_operand;
  unsigned char *branch_side_effects;
  unsigned char *branch_temporary;
  int right_changed;
  ccm1q_expression_view *comma_head;
  int comma_head_changed;
  unsigned char *comma_head_effects;
  SdsExpression *comma_head_rebuilt;
  int address_symbol;
  SdsTypeHeader address_type;
  unsigned char *address_operand;
  SdsExpression *temporary_store_copy;
  SdsTypeHeader temporary_type;
  SdsExpression *temporary_load_copy;
  SdsTypeHeader assignment_result_type;
  SdsTypeHeader *right_comma_tail;
  SdsTypeHeader target_type;
  SdsTypeHeader left_type;
  SdsExpression *rebuilt_assignment;
  unsigned int assignment_type[2];
  SdsTypeHeader *comma_tail;
  SdsExpression *assignment_copy;
  unsigned int right_type[2];
  int assignment_changed;
  SdsExpression *assignment_side_effects;
  SdsTypeHeader *first;
  int right_opcode;
  SdsTypeHeader *result_value;
  SdsTypeHeader assignment_value_type;
  SdsTypeHeader *second;
  unsigned char *scalar_side_effects;
  int scalar_changed;
  unsigned char *scalar_temporary;
  unsigned char *void_call_side_effects;
  SdsTypeHeader type_header;
  unsigned char *operand_node;
  SdsExpression *operand_value;
  SdsTypeHeader operand_type;
  unsigned int comma_left_type[2];
  SdsTypeHeader *comma_left;
  unsigned int *memory_temporary;
  SdsDerivationEntry *call_target;
  SdsTypeHeader destination;
  SdsTypeHeader source;
  int requires_nonregister_path;
  unsigned int *left_side_effects;
  unsigned char *operand_side_effects;
  SdsTypeHeader *operand;
  SdsExpression *rebuilt_node;
  unsigned char *value_temporary;
  SdsTypeHeader *node_view;
  int tree_opcode;

  if ( compiler_options.dump_expression_rewrites )
  {
    lib_printf(str_remove_sides);
    dump_expression_node((int)tree_node);
  }
  node_view = tree_node;
  if ( *(unsigned int *)&tree_node[2].kind_qualifiers )
  {
    if ( *side_effects )
      *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, *(unsigned char **)&node_view[2].kind_qualifiers);
    else
      *side_effects = *(SdsExpression **)&node_view[2].kind_qualifiers;
    node_view = tree_node;
    *(unsigned int *)&tree_node[2].kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
  }
  tree_opcode = CCM1Q_LOW_CHAR(node_view[1].derivation_index);
  if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_CALL) == 0 )
  {
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) != 0 )
    {
      if ( tree_opcode != EXPR_INLINE_CALL_RESULT )
        return remove_sides((SdsTypeHeader *)tree_node[3].derivation_table, side_effects, 4, 0) && eval_en((int)tree_node);
      operand_node = tree_node[3].derivation_table;
      eval_en((int)operand_node);
      copy_words8(&type_header, tree_node);
      if ( (*(unsigned short *)&tree_node[1].kind_qualifiers & 4) != 0 )
      {
        *((unsigned short *)operand_node + 4) |= 4u;
        *((unsigned int *)operand_node + 11) = tree_node[5].derivation_table;
      }
      copy_words8(operand_node, &type_header);
      copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)operand_node);
      if ( header_is_void(&type_header) || !has_side_effects((int)tree_node) )
      {
        void_call_side_effects = 0;
        remove_sides(tree_node, &void_call_side_effects, 4, 0);
        if ( void_call_side_effects )
        {
          void_call_effects = void_call_side_effects;
          void_call_copy = backend_copy_expression_node(tree_node);
          operand_node = make_comma_expression(EXPR_COMMA, void_call_copy, void_call_effects);
          copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)operand_node);
        }
        return 1;
      }
      if ( header_is_scalar(&type_header) || compiler_options.dialect && derivation_has_kind8(&type_header) )
      {
        scalar_side_effects = 0;
        scalar_changed = remove_sides(tree_node, &scalar_side_effects, 4, 0);
        scalar_temporary = (unsigned char *)make_temporary(&type_header);
        scalar_call_copy = backend_copy_expression_node(tree_node);
        scalar_temporary_copy = copy_expression_tree(scalar_temporary);
        operand_node = make_assignment(EXPR_ASSIGN, scalar_temporary_copy, scalar_call_copy);
        if ( scalar_side_effects )
          operand_node = make_comma_expression(EXPR_COMMA, operand_node, scalar_side_effects);
        operand_node = make_comma_expression(EXPR_COMMA, operand_node, scalar_temporary);
        copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)operand_node);
        return scalar_changed;
      }
      if ( type_base_code_scalar(&type_header) )
        ccm_template_error(str_remove_sides_ecalli_agg);
      else
        ccm_template_error(str_remove_sides_ecalli_other);
    }
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY) == 0 )
    {
      if ( tree_opcode != EXPR_CONDITIONAL && tree_opcode != EXPR_CONDITIONAL_EFFECTS )
        return ccm_template_error(str_remove_sides_unknown_op);
      branch_side_effects = 0;
      branch_operand = node_view[3].derivation_table;
      if ( CCM1Q_BYTE_2(branch_operand[1].kind_or_flags) == 18 )
      {
        test_sense = branch_operand[4].polymorphic_payload;
        if ( branch_operand[2].kind_or_flags )
          ccm_template_error(str_remove_sides_unexpected_side);
        branch_operand = (SdsDerivationEntry *)branch_operand[3].polymorphic_payload;
        remove_sides((SdsTypeHeader *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&not_test_type, branch_operand);
          branch_temporary = (unsigned char *)make_temporary(&not_test_type);
          not_effects = branch_side_effects;
          not_value = (SdsExpression *)branch_operand;
          not_temporary_copy = copy_expression_tree(branch_temporary);
          not_saved = make_assignment(EXPR_ASSIGN, not_temporary_copy, not_value);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, not_saved, not_effects);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, branch_operand, branch_temporary);
        }
        branch_operand = (SdsDerivationEntry *)make_logical_not(branch_operand);
        if ( !test_sense )
          branch_operand = (SdsDerivationEntry *)make_logical_not(branch_operand);
      }
      else
      {
        remove_sides((SdsTypeHeader *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&test_type, branch_operand);
          branch_temporary = (unsigned char *)make_temporary(&test_type);
          test_effects = branch_side_effects;
          test_value = (SdsExpression *)branch_operand;
          test_temporary_copy = copy_expression_tree(branch_temporary);
          test_saved = make_assignment(EXPR_ASSIGN, test_temporary_copy, test_value);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, test_saved, test_effects);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, branch_operand, branch_temporary);
        }
      }
      tree_node[3].derivation_table = branch_operand;
      branch_temporary = 0;
      branch_operand = *(SdsDerivationEntry **)&tree_node[4].kind_qualifiers;
      if ( branch_operand )
      {
        branch_side_effects = 0;
        remove_sides((SdsTypeHeader *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&then_type, branch_operand);
          branch_temporary = (unsigned char *)make_temporary(&then_type);
          then_effects = branch_side_effects;
          then_value = (SdsExpression *)branch_operand;
          then_temporary_copy = copy_expression_tree(branch_temporary);
          then_saved = make_assignment(EXPR_ASSIGN, then_temporary_copy, then_value);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, then_saved, then_effects);
          then_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, branch_operand, then_result_copy);
        }
        *(unsigned int *)&tree_node[4].kind_qualifiers = branch_operand;
      }
      branch_operand = tree_node[4].derivation_table;
      if ( branch_operand )
      {
        branch_side_effects = 0;
        remove_sides((SdsTypeHeader *)branch_operand, &branch_side_effects, 4, 0);
        if ( branch_side_effects )
        {
          copy_words8(&else_type, branch_operand);
          if ( branch_temporary )
            copy_words8(branch_temporary, &else_type);
          else
            branch_temporary = (unsigned char *)make_temporary(&else_type);
          else_effects = branch_side_effects;
          else_value = (SdsExpression *)branch_operand;
          else_temporary_copy = copy_expression_tree(branch_temporary);
          else_saved = make_assignment(EXPR_ASSIGN, else_temporary_copy, else_value);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, else_saved, else_effects);
          else_result_copy = copy_expression_tree(branch_temporary);
          branch_operand = (SdsDerivationEntry *)make_comma_expression(EXPR_COMMA, branch_operand, else_result_copy);
        }
        tree_node[4].derivation_table = branch_operand;
      }
      return 0;
    }
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 )
    {
      if ( tree_opcode == EXPR_COMMA )
      {
        comma_head_effects = 0;
        comma_head_changed = remove_sides((SdsTypeHeader *)tree_node[3].derivation_table, &comma_head_effects, 4, 0);
        if ( comma_head_effects )
        {
          comma_head = (ccm1q_expression_view *)tree_node[3].derivation_table;
          comma_head_effects_value = comma_head_effects;
          comma_head_copy = backend_copy_expression_node(comma_head);
          comma_head_rebuilt = make_comma_expression(EXPR_COMMA, comma_head_copy, comma_head_effects_value);
          copy_words48(comma_head, (const ccm1q_expression_view *)comma_head_rebuilt);
          comma_head_changed = 1;
        }
        return remove_sides(*(SdsTypeHeader **)&tree_node[4].kind_qualifiers, side_effects, 4, 0) | comma_head_changed && eval_en((int)tree_node);
      }
      else
      {
        right_changed = remove_sides(*(SdsTypeHeader **)&tree_node[4].kind_qualifiers, side_effects, 4, 0);
        return remove_sides((SdsTypeHeader *)tree_node[3].derivation_table, side_effects, 4, 0) | right_changed && eval_en((int)tree_node);
      }
    }
    assignment_side_effects = 0;
    second = *(SdsTypeHeader **)&tree_node[4].kind_qualifiers;
    first = (SdsTypeHeader *)tree_node[3].derivation_table;
    assignment_changed = remove_sides(second, &assignment_side_effects, tree_opcode, (int)&first);
    assignment_changed |= remove_sides(first, &assignment_side_effects, 4, 0);
    if ( assignment_changed )
    {
      assignment_changed = eval_en((int)tree_node);
      *(unsigned int *)&tree_node[2].kind_qualifiers = assignment_side_effects;
      return assignment_changed | remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
    }
    second = *(SdsTypeHeader **)&tree_node[4].kind_qualifiers;
    right_opcode = CCM1Q_LOW_CHAR(second[1].derivation_index);
    first = (SdsTypeHeader *)tree_node[3].derivation_table;
    if ( right_opcode == EXPR_COMMA )
    {
      copy_words8(assignment_type, tree_node);
      copy_words8(right_type, second);
      comma_tail = *(SdsTypeHeader **)&second[4].kind_qualifiers;
      copy_words8(comma_tail, right_type);
      assignment_copy = backend_copy_expression_node(tree_node);
      assignment_copy->high_word_or_right = (unsigned int)comma_tail;
      if ( assignment_side_effects )
      {
        if ( *side_effects )
          *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, assignment_side_effects);
        else
          *side_effects = assignment_side_effects;
      }
      *(unsigned int *)&second[4].kind_qualifiers = assignment_copy;
      copy_words8(second, assignment_type);
      copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)second);
      return remove_sides(comma_tail, side_effects, parent_opcode, assigned_slot);
    }
    if ( (right_opcode == EXPR_CONDITIONAL || right_opcode == EXPR_CONDITIONAL_EFFECTS) && tree_opcode != EXPR_DIVIDE_ASSIGN && tree_opcode != EXPR_REMAINDER_ASSIGN )
    {
      if ( is_simple_address((int)first) )
      {
        copy_words8(&assignment_value_type, tree_node);
        if ( type_fits_register(&assignment_value_type) )
        {
          copy_words8(&left_type, first);
          copy_words8(&target_type, second);
          then_converted = backend_convert_expression_type(*(SdsExpression **)&second[4].kind_qualifiers, &target_type);
          left_copy = copy_expression_tree(first);
          rebuilt_assignment = make_assignment(tree_opcode, left_copy, then_converted);
          *(unsigned int *)&second[4].kind_qualifiers = rebuilt_assignment;
          else_converted = backend_convert_expression_type((SdsExpression *)second[4].derivation_table, &target_type);
          rebuilt_assignment = make_assignment(tree_opcode, first, else_converted);
          second[4].derivation_table = (SdsDerivationEntry *)rebuilt_assignment;
          rebuilt_assignment = backend_convert_expression_type((SdsExpression *)second, &left_type);
          if ( assignment_side_effects )
          {
            if ( *side_effects )
              *side_effects = make_comma_expression(EXPR_COMMA, *side_effects, assignment_side_effects);
            else
              *side_effects = assignment_side_effects;
          }
          copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)rebuilt_assignment);
          return 0;
        }
      }
    }
    if ( tree_opcode == EXPR_ASSIGN && is_foldable_leaf((int)second) && !header_is_bit_field(tree_node) )
    {
      if ( same_type_class(first, second) )
      {
        result_value = (SdsTypeHeader *)copy_expression_tree(second);
      }
      else
      {
        right_conversion_type = first;
        right_copy = copy_expression_tree(second);
        result_value = (SdsTypeHeader *)backend_convert_expression_type(right_copy, right_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(result_value, tree_node) )
        goto finish_assignment_value;
      if ( (*(unsigned short *)&tree_node[1].kind_qualifiers & 4) == 0 )
      {
        result_value = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)result_value, tree_node);
        goto finish_assignment_value;
      }
    }
    else
    {
      if ( tree_opcode != EXPR_ASSIGN
        || header_is_bit_field(tree_node)
        || CCM1Q_LOW_U8(second[1].derivation_index) != 49
        || !is_foldable_leaf(*(unsigned int *)&second[4].kind_qualifiers) )
      {
        copy_words8(&assignment_result_type, tree_node);
        if ( is_simple_address((int)first) )
        {
          if ( same_type_class(first, &assignment_result_type) )
          {
            if ( assignment_side_effects || !compiler_options.save_postfix_results_in_temporaries )
              result_value = (SdsTypeHeader *)copy_expression_tree(first);
            else
              result_value = 0;
          }
          else if ( (*(unsigned short *)&tree_node[1].kind_qualifiers & 4) != 0 )
          {
            left_copy_for_address = copy_expression_tree(first);
            result_value = (SdsTypeHeader *)convert_for_address(left_copy_for_address, &assignment_result_type);
          }
          else
          {
            left_copy_converted = copy_expression_tree(first);
            result_value = (SdsTypeHeader *)backend_convert_expression_type(left_copy_converted, &assignment_result_type);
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
          copy_words8(&temporary_type, tree_node);
          result_value = (SdsTypeHeader *)make_temporary(&temporary_type);
          temporary_store_copy = copy_expression_tree(result_value);
          copy_words8(temporary_store_copy, second);
          second = (SdsTypeHeader *)make_assignment(EXPR_ASSIGN, temporary_store_copy, (SdsExpression *)second);
          copy_words8(&temporary_type, first);
          temporary_load_copy = copy_expression_tree(result_value);
          copy_words8(temporary_load_copy, first);
          first = (SdsTypeHeader *)make_assignment(EXPR_ASSIGN, first, temporary_load_copy);
          first = (SdsTypeHeader *)make_comma_expression(EXPR_COMMA, second, first);
          copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)first);
        }
        else
        {
          if ( !assignment_side_effects )
            return assignment_changed;
          address_operand = first[3].derivation_table;
          if ( address_operand[10] == 9 )
          {
            address_symbol = *((unsigned int *)address_operand + 7);
            *(unsigned int *)(address_symbol + 8) &= ~0x800u;
            *(unsigned int *)(address_symbol + 8) |= 0x400u;
          }
          copy_words8(&address_type, address_operand);
          result_value = (SdsTypeHeader *)make_temporary(&address_type);
          address_value = (SdsExpression *)address_operand;
          address_temporary_copy = copy_expression_tree(result_value);
          address_operand = make_assignment(EXPR_ASSIGN, address_temporary_copy, address_value);
          assignment_node_copy = backend_copy_expression_node(tree_node);
          address_operand = make_comma_expression(EXPR_COMMA, address_operand, assignment_node_copy);
          copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)address_operand);
          first[3].derivation_table = (SdsDerivationEntry *)result_value;
          copy_words8(&address_type, tree_node);
          result_value = (SdsTypeHeader *)copy_expression_tree(first);
          if ( !same_type_class(&address_type, result_value) )
          {
            if ( (*(unsigned short *)&tree_node[1].kind_qualifiers & 4) != 0 )
              result_value = (SdsTypeHeader *)convert_for_address((SdsExpression *)result_value, &address_type);
            else
              result_value = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)result_value, &address_type);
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
            copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)assignment_side_effects);
          }
        }
        else
        {
          copy_words48(0, (const ccm1q_expression_view *)assignment_side_effects);
        }
        if ( tree_node )
        {
          if ( result_value )
          {
            result_value_operand = result_value;
            node_copy_for_result = backend_copy_expression_node(tree_node);
            result_value = (SdsTypeHeader *)make_comma_expression(EXPR_COMMA, node_copy_for_result, result_value_operand);
            copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)result_value);
          }
        }
        else
        {
          copy_words48(0, (const ccm1q_expression_view *)result_value);
        }
        return assignment_changed;
      }
      right_comma_tail = *(SdsTypeHeader **)&second[4].kind_qualifiers;
      if ( same_type_class(first, right_comma_tail) )
      {
        result_value = (SdsTypeHeader *)copy_expression_tree(right_comma_tail);
      }
      else
      {
        tail_conversion_type = first;
        right_tail_copy = copy_expression_tree(right_comma_tail);
        result_value = (SdsTypeHeader *)backend_convert_expression_type(right_tail_copy, tail_conversion_type);
      }
      assignment_changed = 1;
      if ( same_type_class(result_value, tree_node) )
        goto finish_assignment_value;
      if ( (*(unsigned short *)&tree_node[1].kind_qualifiers & 4) == 0 )
      {
        result_value = (SdsTypeHeader *)backend_convert_expression_type((SdsExpression *)result_value, tree_node);
        goto finish_assignment_value;
      }
    }
    result_value = (SdsTypeHeader *)convert_for_address((SdsExpression *)result_value, tree_node);
    goto finish_assignment_value;
  }
  if ( parent_opcode != EXPR_ASSIGN || !assigned_slot || *(unsigned char *)(*(unsigned int *)assigned_slot + 10) != 19 )
  {
    call_target = tree_opcode == EXPR_CALL_NO_ARGUMENTS ? tree_node[3].derivation_table : *(SdsDerivationEntry **)&tree_node[4].kind_qualifiers;
    copy_words8(&source, call_target);
    ccm_header_base_step(&source, &destination);
    if ( !header_is_void(&destination) )
    {
      result_type_class = backend_type_class(&destination);
      backend_select_result_rule(result_type_class, &requires_nonregister_path);
      if ( requires_nonregister_path )
      {
        if ( tree_opcode != EXPR_CALL_WITH_RESULT_ADDRESS )
        {
          memory_temporary = (unsigned int *)make_temporary(&destination);
          memory_call_copy = backend_copy_expression_node(tree_node);
          memory_temporary_copy = copy_expression_tree(memory_temporary);
          rebuilt_node = make_assignment(EXPR_ASSIGN, memory_temporary_copy, memory_call_copy);
          copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)rebuilt_node);
          return remove_sides(tree_node, side_effects, parent_opcode, assigned_slot);
        }
      }
    }
  }
  operand_side_effects = 0;
  left_side_effects = 0;
  if ( tree_opcode == EXPR_CALL_WITH_ARGUMENTS )
  {
    comma_left = (SdsTypeHeader *)tree_node[3].derivation_table;
    remove_sides(comma_left, &left_side_effects, 4, 0);
    if ( left_side_effects )
    {
      copy_words8(comma_left_type, left_side_effects);
      comma_left_effects = left_side_effects;
      comma_left_copy = backend_copy_expression_node(comma_left);
      rebuilt_node = make_node(EXPR_COMMA, (unsigned int)comma_left_copy, (unsigned int)comma_left_effects, comma_left_type);
      copy_words48((ccm1q_expression_view *)comma_left, (const ccm1q_expression_view *)rebuilt_node);
    }
    operand = *(SdsTypeHeader **)&tree_node[4].kind_qualifiers;
    remove_sides(operand, &operand_side_effects, 4, 0);
    if ( !operand_side_effects && !left_side_effects )
      return 0;
  }
  else
  {
    operand = (SdsTypeHeader *)tree_node[3].derivation_table;
    remove_sides(operand, &operand_side_effects, 4, 0);
    if ( !operand_side_effects )
      return 0;
  }
  if ( operand_side_effects )
  {
    operand_value = (SdsExpression *)operand[3].derivation_table;
    copy_words8(&operand_type, operand_value);
    value_temporary = (unsigned char *)make_temporary(&operand_type);
    operand_effects = operand_side_effects;
    operand_temporary_copy = copy_expression_tree(value_temporary);
    operand_saved = make_assignment(EXPR_ASSIGN, operand_temporary_copy, operand_value);
    operand_with_effects = make_comma_expression(EXPR_COMMA, operand_saved, operand_effects);
    operand_value = make_comma_expression(EXPR_COMMA, operand_with_effects, value_temporary);
    operand[3].derivation_table = (SdsDerivationEntry *)operand_value;
  }
  if ( tree_opcode == EXPR_CALL_WITH_ARGUMENTS )
    *(unsigned int *)&tree_node[4].kind_qualifiers = operand;
  else
    tree_node[3].derivation_table = (SdsDerivationEntry *)operand;
  if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 && !header_is_void(tree_node) )
  {
    value_temporary = (unsigned char *)make_temporary(tree_node);
    result_temporary_value = value_temporary;
    result_value_copy = backend_copy_expression_node(tree_node);
    result_temporary_copy = copy_expression_tree(value_temporary);
    result_saved = make_assignment(EXPR_ASSIGN, result_temporary_copy, result_value_copy);
    rebuilt_node = make_comma_expression(EXPR_COMMA, result_saved, result_temporary_value);
    copy_words48((ccm1q_expression_view *)tree_node, (const ccm1q_expression_view *)rebuilt_node);
  }
  return 0;
}
