/* Maps operator tokens to spelling or constructs the identifier from a conversion type. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int cxx_conversion_spelling_diagnosed;
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl cxx_spell_conversion_declarator(char *, SdsTypeHeader *);
extern void __cdecl cxx_spell_conversion_base_type(char *Destination, SdsTypeHeader *type_header);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_cxx_operator_conversion_prefix[];
extern char __cdecl cxx_append_identifier_component(char *name_component);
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
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_opname[];
extern char str_cxx_operator_prefix[];
void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeader *conversion_type);

void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeader *conversion_type)
{
  char *operator_spelling;
  SdsTypeHeader type_copy;
  char derivation_spelling[256];
  char base_spelling[256];

  switch ( operator_token )
  {
    case TOKEN_NONE:
      cxx_conversion_spelling_diagnosed = 0;
      copy_words8((unsigned int *)&type_copy, (const unsigned int *)conversion_type);
      cxx_spell_conversion_declarator(derivation_spelling, &type_copy);
      cxx_spell_conversion_base_type(base_spelling, &type_copy);
      lib_strcpy(&identifier_text, str_cxx_operator_conversion_prefix);
      cxx_append_identifier_component(base_spelling);
      cxx_append_identifier_component(derivation_spelling);
      return;
    case TOKEN_LESS:
      operator_spelling = str_cxx_operator_less_than;
      goto publish_spelling;
    case TOKEN_GREATER:
      operator_spelling = str_cxx_operator_greater_than;
      goto publish_spelling;
    case TOKEN_PLUS:
      operator_spelling = str_cxx_operator_plus;
      goto publish_spelling;
    case TOKEN_MINUS:
      operator_spelling = str_cxx_operator_minus;
      goto publish_spelling;
    case TOKEN_AMPERSAND:
      operator_spelling = str_cxx_operator_and;
      goto publish_spelling;
    case TOKEN_PIPE:
      operator_spelling = str_cxx_operator_or;
      goto publish_spelling;
    case TOKEN_STAR:
      operator_spelling = str_cxx_operator_multiply;
      goto publish_spelling;
    case TOKEN_SLASH:
      operator_spelling = str_cxx_operator_divide;
      goto publish_spelling;
    case TOKEN_PERCENT:
      operator_spelling = str_cxx_operator_remainder;
      goto publish_spelling;
    case TOKEN_CARET:
      operator_spelling = str_cxx_operator_xor;
      goto publish_spelling;
    case TOKEN_ASSIGN:
      operator_spelling = str_cxx_operator_assign;
      goto publish_spelling;
    case TOKEN_EXCLAMATION:
      operator_spelling = str_cxx_operator_logical_not;
      goto publish_spelling;
    case TOKEN_LEFT_PAREN:
      operator_spelling = str_cxx_operator_call;
      goto publish_spelling;
    case TOKEN_LEFT_BRACKET:
      operator_spelling = str_cxx_operator_subscript;
      goto publish_spelling;
    case TOKEN_LESS_EQUAL:
      operator_spelling = str_cxx_operator_less_equal;
      goto publish_spelling;
    case TOKEN_GREATER_EQUAL:
      operator_spelling = str_cxx_operator_greater_equal;
      goto publish_spelling;
    case TOKEN_ADD_ASSIGN:
      operator_spelling = str_cxx_operator_add_assign;
      goto publish_spelling;
    case TOKEN_SUBTRACT_ASSIGN:
      operator_spelling = str_cxx_operator_subtract_assign;
      goto publish_spelling;
    case TOKEN_AND_ASSIGN:
      operator_spelling = str_cxx_operator_and_assign;
      goto publish_spelling;
    case TOKEN_OR_ASSIGN:
      operator_spelling = str_cxx_operator_or_assign;
      goto publish_spelling;
    case TOKEN_MULTIPLY_ASSIGN:
      operator_spelling = str_cxx_operator_multiply_assign;
      goto publish_spelling;
    case TOKEN_DIVIDE_ASSIGN:
      operator_spelling = str_cxx_operator_divide_assign;
      goto publish_spelling;
    case TOKEN_REMAINDER_ASSIGN:
      operator_spelling = str_cxx_operator_remainder_assign;
      goto publish_spelling;
    case TOKEN_XOR_ASSIGN:
      operator_spelling = str_cxx_operator_xor_assign;
      goto publish_spelling;
    case TOKEN_EQUAL:
      operator_spelling = str_cxx_operator_equal;
      goto publish_spelling;
    case TOKEN_NOT_EQUAL:
      operator_spelling = str_cxx_operator_not_equal;
      goto publish_spelling;
    case TOKEN_ARROW:
      operator_spelling = str_cxx_operator_arrow;
      goto publish_spelling;
    case TOKEN_SHIFT_LEFT:
      operator_spelling = str_cxx_operator_left_shift;
      goto publish_spelling;
    case TOKEN_SHIFT_RIGHT:
      operator_spelling = str_cxx_operator_right_shift;
      goto publish_spelling;
    case TOKEN_INCREMENT:
      operator_spelling = str_cxx_operator_increment;
      goto publish_spelling;
    case TOKEN_DECREMENT:
      operator_spelling = str_cxx_operator_decrement;
      goto publish_spelling;
    case TOKEN_LOGICAL_AND:
      operator_spelling = str_cxx_operator_logical_and;
      goto publish_spelling;
    case TOKEN_LOGICAL_OR:
      operator_spelling = str_cxx_operator_logical_or;
      goto publish_spelling;
    case TOKEN_TILDE:
      operator_spelling = str_cxx_operator_complement;
      goto publish_spelling;
    case TOKEN_COMMA:
      operator_spelling = str_cxx_operator_comma;
      goto publish_spelling;
    case TOKEN_SHIFT_LEFT_ASSIGN:
      operator_spelling = str_cxx_operator_left_shift_assign;
      goto publish_spelling;
    case TOKEN_SHIFT_RIGHT_ASSIGN:
      operator_spelling = str_cxx_operator_right_shift_assign;
      goto publish_spelling;
    case TOKEN_ARROW_STAR:
      operator_spelling = str_cxx_operator_arrow_star;
      goto publish_spelling;
    case TOKEN_KEYWORD_DELETE:
      operator_spelling = str_cxx_operator_delete;
      goto publish_spelling;
    case TOKEN_KEYWORD_NEW:
      operator_spelling = str_cxx_operator_new;
      goto publish_spelling;
    default:
      ccm_template_error(str_opname);
publish_spelling:
      lib_strcpy(&identifier_text, str_cxx_operator_prefix);
      cxx_append_identifier_component(operator_spelling);
      return;
  }
}
