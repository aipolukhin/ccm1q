#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "expression_parser.h"
#include "driver_diagnostics.h"
#include "declarator_types.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"
#include "options_file.h"

int next_token(void);
int cxx_resolve_unary_operator(int, SdsExpression **, unsigned char *, int);
extern char str_cannot_take_the_address_of_a_cas[];
SdsExpression *cxx_parse_new_expression(int global_scope);
extern char str_type_definition_not_allowed_in_t[];
extern char str_storage_class_invalid_in_type_na[];
extern int identifier_pending;
int unget_token(void);
int sizeof_units(SdsTypeHeader *type_header);
extern char str_sizeof_has_value_zero[];
extern short char_type_width;
extern SdsTypeHeader *sizeof_result_type;
void normalize_constant(SdsExpression *node);
SdsExpression *cxx_make_delete_expression(SdsExpression *operand, int global_scope, int array_delete);
SdsExpression *parse_unary(int parse_flags, unsigned char *pending_indirection)
{
  SdsExpression *result;
  SdsTypeHeader sizeof_type;
  unsigned char operand_indirection[4];
  unsigned int size_value;
  unsigned char inline_flag[4];
  int global_scope;
  int array_delete;
  unsigned char storage_class[4];
  SdsExpression *operand;
  int token;
  int operand_flags;
  SdsTypeHeader specifier_type;

  *pending_indirection = 0;
  global_scope = 0;
  if ( (parse_flags & 1) != 0 )
    token = TOKEN_IDENTIFIER;
  else
    token = next_token();
  operand_flags = parse_flags & 4;
  switch ( token )
  {
    case TOKEN_PLUS:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_unary_plus(operand);
      break;
    case TOKEN_MINUS:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_negate(operand);
      break;
    case TOKEN_AMPERSAND:
      operand = parse_unary(operand_flags, operand_indirection);
      if ( (operand->flags & EXPR_EXPLICIT_CAST) != 0 )
        ccm_raw_template_message(str_cannot_take_the_address_of_a_cas);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, operand_indirection, 0) )
      {
        result = operand;
      }
      else
      {
        if ( operand_indirection[0] )
          operand = make_address_of(operand);
        else
          operand = make_address_of_function(operand);
        result = operand;
      }
      break;
    case TOKEN_STAR:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_indirection(operand);
      break;
    case TOKEN_EXCLAMATION:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_logical_not(operand);
      break;
    case TOKEN_INCREMENT:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_increment(operand, 1, 0);
      break;
    case TOKEN_DECREMENT:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_increment(operand, 0, 0);
      break;
    case TOKEN_TILDE:
      operand = parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = make_complement(operand);
      break;
    case TOKEN_SCOPE:
      token = next_token();
      if ( token != TOKEN_KEYWORD_NEW )
      {
        global_scope = 1;
        if ( token != TOKEN_KEYWORD_DELETE )
          goto parse_postfix_operand;
        goto parse_delete_expression;
      }
      result = (SdsExpression *)cxx_parse_new_expression(1);
      break;
    case TOKEN_KEYWORD_SIZEOF:
      if ( next_token() == TOKEN_LEFT_PAREN )
      {
        if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, 0) && compiler_options.dialect )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( storage_class[0] || inline_flag[0] )
          ccm_raw_template_message(str_storage_class_invalid_in_type_na);
        if ( specifier_type.kind_qualifiers )
        {
          parse_declared_type(&specifier_type, &sizeof_type, 2);
        }
        else
        {
          if ( identifier_pending )
          {
            operand = parse_expression(operand_flags | SDS_EXPRESSION_HAVE_IDENTIFIER);
            identifier_pending = 0;
          }
          else
          {
            operand = parse_expression(operand_flags);
          }
          copy_type_header(&sizeof_type, operand);
        }
        expect_token(TOKEN_RIGHT_PAREN);
      }
      else
      {
        unget_token();
        operand = parse_unary_value(operand_flags);
        copy_type_header(&sizeof_type, operand);
      }
      size_value = sizeof_units(&sizeof_type);
      if ( !size_value )
        ccm_raw_template_message(str_sizeof_has_value_zero);
      if ( char_type_width > 1 )
        size_value /= (unsigned int)char_type_width;
      operand = make_typed_constant(size_value, sizeof_result_type);
      normalize_constant(operand);
      result = operand;
      break;
    case TOKEN_KEYWORD_DELETE:
parse_delete_expression:
      array_delete = 0;
      if ( next_token() == TOKEN_LEFT_BRACKET )
      {
        expect_token(TOKEN_RIGHT_BRACKET);
        array_delete = 1;
      }
      else
      {
        unget_token();
      }
      operand = parse_unary_value(operand_flags);
      result = (SdsExpression *)cxx_make_delete_expression(operand, global_scope, array_delete);
      break;
    case TOKEN_KEYWORD_NEW:
      result = (SdsExpression *)cxx_parse_new_expression(0);
      break;
    default:
parse_postfix_operand:
      if ( (parse_flags & 1) == 0 )
        unget_token();
      result = parse_postfix_expression(parse_flags, pending_indirection, global_scope);
      break;
  }
  return result;
}
