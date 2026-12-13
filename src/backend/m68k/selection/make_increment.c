#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl decay_operand(SdsExpression *source);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl cxx_member_address(SdsExpression *);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern int __cdecl ispvol(SdsTypeHeader *source);
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_operand_for_or[];
extern int __cdecl header_is_scalar(SdsTypeHeader *type_header);
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_find_indirection_operand(const SdsExpression *);
extern int __cdecl cxx_is_class_conditional(const SdsExpression *);
SdsExpression *__cdecl make_increment(SdsExpression *operand, int increment_up, int postfix);

SdsExpression *__cdecl make_increment(SdsExpression *operand, int increment_up, int postfix)
{
  SdsExpression *member_address;
  SdsExpression *address_temporary_copy;
  SdsExpression *stepped_copy;
  SdsExpression *saved_temporary_copy;
  SdsExpression *saved_step_constant;
  SdsExpression *saved_step_assignment;
  SdsExpression *save_and_step;
  SdsExpression *prefix_step_constant;
  SdsExpression *postfix_step_constant;
  SdsExpression *saved_operand_copy;
  SdsExpression *save_assignment;
  SdsExpression *saved_value;
  SdsExpression *deferred_step;
  SdsExpression *pending_effects;
  SdsExpression *new_pending_effects;
  SdsExpression *address_temporary;
  SdsTypeHeader *address_operand;
  SdsExpression *address_tree;
  SdsExpression *address_assignment;
  char operand_type[8];
  SdsTypeHeader *type_header;
  bool volatile_address;
  SdsExpression *lvalue;

  lvalue = decay_operand(operand);
  type_header = &lvalue->type_header;
  if ( header_is_scalar(&lvalue->type_header)
    && !derivation_has_kind16(type_header)
    && (CCM1Q_LOW_U8(type_header[1].derivation_index) == 19
     || CCM1Q_LOW_U8(type_header[1].derivation_index) == 10
     || compiler_options.dialect && (cxx_find_indirection_operand((const SdsExpression *)lvalue) || cxx_is_class_conditional((const SdsExpression *)lvalue))) )
  {
    copy_words8(operand_type, type_header);
    if ( lvalue->opcode != EXPR_INDIRECTION && lvalue->opcode != EXPR_REGISTER )
    {
      member_address = (SdsExpression *)cxx_member_address((SdsExpression *)&lvalue->type_header);
      lvalue = make_indirection(member_address);
    }
    volatile_address = lvalue->opcode == EXPR_INDIRECTION
       && (address_operand = (SdsTypeHeader *)lvalue->value_or_left, ispvol(address_operand))
       && !has_side_effects((int)address_operand);
    if ( postfix && has_side_effects((int)lvalue) )
    {
      address_tree = (SdsExpression *)lvalue->value_or_left;
      if ( volatile_address )
      {
        address_assignment = 0;
      }
      else
      {
        address_temporary = make_temporary(&address_tree->type_header);
        address_temporary_copy = copy_expression_tree(address_temporary);
        address_assignment = make_assignment(EXPR_ASSIGN, address_temporary_copy, address_tree);
        lvalue->value_or_left = (unsigned int)address_temporary;
      }
    }
    else
    {
      address_assignment = 0;
    }
    if ( postfix )
    {
      if ( compiler_options.save_postfix_results_in_temporaries )
      {
        saved_value = make_temporary(&lvalue->type_header);
        saved_operand_copy = copy_expression_tree(lvalue);
        saved_temporary_copy = copy_expression_tree(saved_value);
        save_assignment = make_assignment(EXPR_ASSIGN, saved_temporary_copy, saved_operand_copy);
        saved_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
        saved_step_assignment = make_assignment(EXPR_ADD_ASSIGN, lvalue, saved_step_constant);
        save_and_step = make_comma_expression(EXPR_COMMA, save_assignment, saved_step_assignment);
        lvalue = make_comma_expression(EXPR_COMMA, save_and_step, saved_value);
      }
      else
      {
        postfix_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
        stepped_copy = copy_expression_tree(lvalue);
        deferred_step = make_assignment(EXPR_ADD_ASSIGN, stepped_copy, postfix_step_constant);
        pending_effects = (SdsExpression *)lvalue->pending_effects;
        if ( pending_effects )
          new_pending_effects = make_comma_expression(EXPR_COMMA, pending_effects, deferred_step);
        else
          new_pending_effects = deferred_step;
        lvalue->pending_effects = (unsigned int)new_pending_effects;
      }
    }
    else
    {
      prefix_step_constant = make_int_constant(increment_up == 0 ? -1 : 1);
      lvalue = make_assignment(EXPR_ADD_ASSIGN, lvalue, prefix_step_constant);
    }
    if ( address_assignment )
      return make_comma_expression(EXPR_COMMA, address_assignment, lvalue);
    return lvalue;
  }
  else
  {
    ccm_raw_template_message(str_invalid_operand_for_or);
    return make_int_constant(0);
  }
}
