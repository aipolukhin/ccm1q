/* Maps operator tokens to spelling or constructs the identifier from a conversion type. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "driver_diagnostics.h"
#include "record_copy.h"
#include "scanner_tokens.h"

extern int cxx_conversion_spelling_diagnosed;
void cxx_spell_conversion_declarator(char *, SdsTypeHeader *);
void cxx_spell_conversion_base_type(char *Destination, SdsTypeHeader *type_header);
char *lib_strcpy(char *Destination, const char *Source);
extern char identifier_text[];
extern char str_cxx_operator_conversion_prefix[];
extern char str_cxx_operator_less_than[];
extern char str_cxx_operator_greater_than[];
extern char str_cxx_operator_plus[];
extern char str_cxx_operator_minus[];
extern char str_cxx_operator_and[];
extern char str_cxx_operator_or[];
extern char str_cxx_operator_multiply[];
extern char str_cxx_operator_divide[];
extern char str_cxx_operator_remainder[];
extern char str_cxx_operator_xor[];
extern char str_cxx_operator_assign[];
extern char str_cxx_operator_logical_not[];
extern char str_cxx_operator_call[];
extern char str_cxx_operator_subscript[];
extern char str_cxx_operator_less_equal[];
extern char str_cxx_operator_greater_equal[];
extern char str_cxx_operator_add_assign[];
extern char str_cxx_operator_subtract_assign[];
extern char str_cxx_operator_and_assign[];
extern char str_cxx_operator_or_assign[];
extern char str_cxx_operator_multiply_assign[];
extern char str_cxx_operator_divide_assign[];
extern char str_cxx_operator_remainder_assign[];
extern char str_cxx_operator_xor_assign[];
extern char str_cxx_operator_equal[];
extern char str_cxx_operator_not_equal[];
extern char str_cxx_operator_arrow[];
extern char str_cxx_operator_left_shift[];
extern char str_cxx_operator_right_shift[];
extern char str_cxx_operator_increment[];
extern char str_cxx_operator_decrement[];
extern char str_cxx_operator_logical_and[];
extern char str_cxx_operator_logical_or[];
extern char str_cxx_operator_complement[];
extern char str_cxx_operator_comma[];
extern char str_cxx_operator_left_shift_assign[];
extern char str_cxx_operator_right_shift_assign[];
extern char str_cxx_operator_arrow_star[];
extern char str_cxx_operator_delete[];
extern char str_cxx_operator_new[];
extern char str_opname[];
extern char str_cxx_operator_prefix[];
void cxx_spell_operator_name(int operator_token, const SdsTypeHeader *conversion_type)
{
  const char *operator_spelling;
  SdsTypeHeader type_copy;
  char derivation_spelling[256];
  char base_spelling[256];

  switch ( operator_token )
  {
    case TOKEN_NONE:
      cxx_conversion_spelling_diagnosed = 0;
      copy_type_header(&type_copy, conversion_type);
      cxx_spell_conversion_declarator(derivation_spelling, &type_copy);
      cxx_spell_conversion_base_type(base_spelling, &type_copy);
      lib_strcpy(identifier_text, str_cxx_operator_conversion_prefix);
      cxx_append_identifier_component(base_spelling);
      cxx_append_identifier_component(derivation_spelling);
      return;
    case TOKEN_LESS:
      operator_spelling = str_cxx_operator_less_than;
      break;
    case TOKEN_GREATER:
      operator_spelling = str_cxx_operator_greater_than;
      break;
    case TOKEN_PLUS:
      operator_spelling = str_cxx_operator_plus;
      break;
    case TOKEN_MINUS:
      operator_spelling = str_cxx_operator_minus;
      break;
    case TOKEN_AMPERSAND:
      operator_spelling = str_cxx_operator_and;
      break;
    case TOKEN_PIPE:
      operator_spelling = str_cxx_operator_or;
      break;
    case TOKEN_STAR:
      operator_spelling = str_cxx_operator_multiply;
      break;
    case TOKEN_SLASH:
      operator_spelling = str_cxx_operator_divide;
      break;
    case TOKEN_PERCENT:
      operator_spelling = str_cxx_operator_remainder;
      break;
    case TOKEN_CARET:
      operator_spelling = str_cxx_operator_xor;
      break;
    case TOKEN_ASSIGN:
      operator_spelling = str_cxx_operator_assign;
      break;
    case TOKEN_EXCLAMATION:
      operator_spelling = str_cxx_operator_logical_not;
      break;
    case TOKEN_LEFT_PAREN:
      operator_spelling = str_cxx_operator_call;
      break;
    case TOKEN_LEFT_BRACKET:
      operator_spelling = str_cxx_operator_subscript;
      break;
    case TOKEN_LESS_EQUAL:
      operator_spelling = str_cxx_operator_less_equal;
      break;
    case TOKEN_GREATER_EQUAL:
      operator_spelling = str_cxx_operator_greater_equal;
      break;
    case TOKEN_ADD_ASSIGN:
      operator_spelling = str_cxx_operator_add_assign;
      break;
    case TOKEN_SUBTRACT_ASSIGN:
      operator_spelling = str_cxx_operator_subtract_assign;
      break;
    case TOKEN_AND_ASSIGN:
      operator_spelling = str_cxx_operator_and_assign;
      break;
    case TOKEN_OR_ASSIGN:
      operator_spelling = str_cxx_operator_or_assign;
      break;
    case TOKEN_MULTIPLY_ASSIGN:
      operator_spelling = str_cxx_operator_multiply_assign;
      break;
    case TOKEN_DIVIDE_ASSIGN:
      operator_spelling = str_cxx_operator_divide_assign;
      break;
    case TOKEN_REMAINDER_ASSIGN:
      operator_spelling = str_cxx_operator_remainder_assign;
      break;
    case TOKEN_XOR_ASSIGN:
      operator_spelling = str_cxx_operator_xor_assign;
      break;
    case TOKEN_EQUAL:
      operator_spelling = str_cxx_operator_equal;
      break;
    case TOKEN_NOT_EQUAL:
      operator_spelling = str_cxx_operator_not_equal;
      break;
    case TOKEN_ARROW:
      operator_spelling = str_cxx_operator_arrow;
      break;
    case TOKEN_SHIFT_LEFT:
      operator_spelling = str_cxx_operator_left_shift;
      break;
    case TOKEN_SHIFT_RIGHT:
      operator_spelling = str_cxx_operator_right_shift;
      break;
    case TOKEN_INCREMENT:
      operator_spelling = str_cxx_operator_increment;
      break;
    case TOKEN_DECREMENT:
      operator_spelling = str_cxx_operator_decrement;
      break;
    case TOKEN_LOGICAL_AND:
      operator_spelling = str_cxx_operator_logical_and;
      break;
    case TOKEN_LOGICAL_OR:
      operator_spelling = str_cxx_operator_logical_or;
      break;
    case TOKEN_TILDE:
      operator_spelling = str_cxx_operator_complement;
      break;
    case TOKEN_COMMA:
      operator_spelling = str_cxx_operator_comma;
      break;
    case TOKEN_SHIFT_LEFT_ASSIGN:
      operator_spelling = str_cxx_operator_left_shift_assign;
      break;
    case TOKEN_SHIFT_RIGHT_ASSIGN:
      operator_spelling = str_cxx_operator_right_shift_assign;
      break;
    case TOKEN_ARROW_STAR:
      operator_spelling = str_cxx_operator_arrow_star;
      break;
    case TOKEN_KEYWORD_DELETE:
      operator_spelling = str_cxx_operator_delete;
      break;
    case TOKEN_KEYWORD_NEW:
      operator_spelling = str_cxx_operator_new;
      break;
    default:
      report_internal_error(str_opname);
  }

  lib_strcpy(identifier_text, str_cxx_operator_prefix);
  cxx_append_identifier_component(operator_spelling);
}
