#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int next_token(void);
extern unsigned int __cdecl parse_unary_value(int);
extern unsigned int __cdecl make_unary_plus(SdsExpression *node);
extern int __cdecl cxx_resolve_unary_operator(int, SdsExpression **, unsigned char *, int);
extern unsigned int __cdecl make_negate(SdsExpression *node);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_cannot_take_the_address_of_a_cas[];
extern unsigned int __cdecl make_address_of(SdsExpression *);
extern unsigned int __cdecl make_address_of_function(SdsExpression *);
extern int __cdecl make_indirection(unsigned char *);
extern int __cdecl make_logical_not(unsigned char *);
extern unsigned int __cdecl make_increment(SdsExpression *, unsigned int, unsigned int);
extern unsigned int __cdecl make_complement(SdsExpression *node);
extern SdsExpression *__cdecl cxx_parse_new_expression(int global_scope);
extern char str_type_definition_not_allowed_in_t[];
extern unsigned int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned int);
extern char str_storage_class_invalid_in_type_na[];
extern unsigned int __cdecl parse_declared_type(SdsTypeHeader *, SdsTypeHeader *, int);
extern unsigned int __cdecl parse_expression(int);
extern int identifier_pending;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl expect_token(int);
extern int __cdecl unget_token(void);
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
extern char str_sizeof_has_value_zero[];
extern short char_type_width;
extern int __cdecl make_typed_constant(int, unsigned int *);
extern SdsTypeHeader *sizeof_result_type;
extern void __cdecl normalize_constant(SdsExpression *node);
extern SdsExpression *__cdecl cxx_make_delete_expression(SdsExpression *operand, int global_scope, int array_delete);
extern SdsTypeHeader *__cdecl parse_postfix_expression(int, unsigned char *, int);
SdsExpression *__cdecl parse_unary(int parse_flags, unsigned char *pending_indirection);

SdsExpression *__cdecl parse_unary(int parse_flags, unsigned char *pending_indirection)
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
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_unary_plus(operand);
      break;
    case TOKEN_MINUS:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_negate(operand);
      break;
    case TOKEN_AMPERSAND:
      operand = (SdsExpression *)parse_unary(operand_flags, operand_indirection);
      if ( (operand->flags & 0x100) != 0 )
        ccm_raw_template_message(str_cannot_take_the_address_of_a_cas);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, operand_indirection, 0) )
      {
        result = operand;
      }
      else
      {
        if ( operand_indirection[0] )
          operand = (SdsExpression *)make_address_of(operand);
        else
          operand = (SdsExpression *)make_address_of_function(operand);
        result = operand;
      }
      break;
    case TOKEN_STAR:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_indirection(operand);
      break;
    case TOKEN_EXCLAMATION:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_logical_not(operand);
      break;
    case TOKEN_INCREMENT:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_increment(operand, 1, 0);
      break;
    case TOKEN_DECREMENT:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_increment(operand, 0, 0);
      break;
    case TOKEN_TILDE:
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      if ( compiler_options.dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsExpression *)make_complement(operand);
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
            operand = (SdsExpression *)parse_expression(operand_flags | 1);
            identifier_pending = 0;
          }
          else
          {
            operand = (SdsExpression *)parse_expression(operand_flags);
          }
          copy_words8(&sizeof_type, operand);
        }
        expect_token(TOKEN_RIGHT_PAREN);
      }
      else
      {
        unget_token();
        operand = (SdsExpression *)parse_unary_value(operand_flags);
        copy_words8(&sizeof_type, operand);
      }
      size_value = sizeof_units(&sizeof_type);
      if ( !size_value )
        ccm_raw_template_message(str_sizeof_has_value_zero);
      if ( char_type_width > 1 )
        size_value /= (unsigned int)char_type_width;
      operand = (SdsExpression *)make_typed_constant(size_value, sizeof_result_type);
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
      operand = (SdsExpression *)parse_unary_value(operand_flags);
      result = (SdsExpression *)cxx_make_delete_expression(operand, global_scope, array_delete);
      break;
    case TOKEN_KEYWORD_NEW:
      result = (SdsExpression *)cxx_parse_new_expression(0);
      break;
    default:
parse_postfix_operand:
      if ( (parse_flags & 1) == 0 )
        unget_token();
      result = (SdsExpression *)parse_postfix_expression(parse_flags, pending_indirection, global_scope);
      break;
  }
  return result;
}
