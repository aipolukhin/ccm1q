/* Reads an overloaded operator token or conversion type and publishes the synthesized identifier. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int next_token();
extern int unget_token();
extern int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_storage_class_invalid_in_type_na[];
extern int __cdecl parse_declared_type(unsigned int *, int, int);
extern char str_conversion_operator_cannot_retur[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern void __cdecl cxx_spell_operator_name(int, const SdsTypeHeader *);
extern char str_invalid_operator_function_type[];
void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeader *type_header);

void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeader *type_header)
{
  unsigned char secondary_specifier[4];
  int operator_token;
  SdsTypeHeader parsed_type;
  unsigned char storage_specifier[4];

  operator_token = next_token();
  switch ( operator_token )
  {
    case TOKEN_LESS:
    case TOKEN_GREATER:
    case TOKEN_PLUS:
    case TOKEN_MINUS:
    case TOKEN_AMPERSAND:
    case TOKEN_PIPE:
    case TOKEN_STAR:
    case TOKEN_SLASH:
    case TOKEN_PERCENT:
    case TOKEN_CARET:
    case TOKEN_ASSIGN:
    case TOKEN_EXCLAMATION:
    case TOKEN_LESS_EQUAL:
    case TOKEN_GREATER_EQUAL:
    case TOKEN_ADD_ASSIGN:
    case TOKEN_SUBTRACT_ASSIGN:
    case TOKEN_AND_ASSIGN:
    case TOKEN_OR_ASSIGN:
    case TOKEN_MULTIPLY_ASSIGN:
    case TOKEN_DIVIDE_ASSIGN:
    case TOKEN_REMAINDER_ASSIGN:
    case TOKEN_XOR_ASSIGN:
    case TOKEN_EQUAL:
    case TOKEN_NOT_EQUAL:
    case TOKEN_ARROW:
    case TOKEN_SHIFT_LEFT:
    case TOKEN_SHIFT_RIGHT:
    case TOKEN_INCREMENT:
    case TOKEN_DECREMENT:
    case TOKEN_LOGICAL_AND:
    case TOKEN_LOGICAL_OR:
    case TOKEN_TILDE:
    case TOKEN_COMMA:
    case TOKEN_SHIFT_LEFT_ASSIGN:
    case TOKEN_SHIFT_RIGHT_ASSIGN:
    case TOKEN_ARROW_STAR:
    case TOKEN_KEYWORD_DELETE:
    case TOKEN_KEYWORD_NEW:
      goto publish_operator;
    case TOKEN_LEFT_PAREN:
      if ( next_token() != TOKEN_RIGHT_PAREN )
        goto invalid_operator;
      goto publish_operator;
    case TOKEN_LEFT_BRACKET:
      if ( next_token() == TOKEN_RIGHT_BRACKET )
        goto publish_operator;
      goto invalid_operator;
    case TOKEN_SCOPE:
    case TOKEN_IDENTIFIER:
    case TOKEN_KEYWORD_CHAR:
    case TOKEN_KEYWORD_CONST:
    case TOKEN_KEYWORD_DOUBLE:
    case TOKEN_KEYWORD_FLOAT:
    case TOKEN_KEYWORD_INT:
    case TOKEN_KEYWORD_LONG:
    case TOKEN_KEYWORD_SHORT:
    case TOKEN_KEYWORD_SIGNED:
    case TOKEN_KEYWORD_UNSIGNED:
    case TOKEN_KEYWORD_VOID:
    case TOKEN_KEYWORD_VOLATILE:
      unget_token();
      parse_type_specifiers(&parsed_type, storage_specifier, secondary_specifier, 0);
      if ( storage_specifier[0] || secondary_specifier[0] )
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);
      parse_declared_type(&parsed_type, (int)type_header, 8);
      if ( header_is_function(type_header) )
        ccm_raw_template_message(str_conversion_operator_cannot_retur);
      operator_token = TOKEN_NONE;
publish_operator:
      *operator_token_out = operator_token;
      cxx_spell_operator_name(operator_token, type_header);
      break;
    default:
invalid_operator:
      unget_token();
      ccm_raw_template_message(str_invalid_operator_function_type);
      break;
  }
}
