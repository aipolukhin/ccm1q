#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_noside[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
void __cdecl strip_operators(ccm1q_expression_view *expression);

void __cdecl strip_operators(ccm1q_expression_view *expression)
{
  ccm1q_type_header_view saved_type;
  ccm1q_expression_view *destination;
  int opcode;

  if ( expression )
  {
    while ( 1 )
    {
      opcode = (char)expression->opcode;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) != 0 )
        ccm_template_error(str_noside);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) == 0 && opcode != EXPR_DECREMENT_IN_PLACE && opcode != EXPR_INCREMENT_IN_PLACE )
        break;
      destination = expression;
      if ( opcode == EXPR_DECREMENT_IN_PLACE )
      {
        expression->opcode = EXPR_ADD;
        *(unsigned int *)(destination->high_word_or_right + 28) = -*(unsigned int *)(destination->high_word_or_right + 28);
      }
      else
      {
        copy_words8((unsigned int *)&saved_type, (unsigned int *)&expression->type_header);
        copy_words48(destination, (ccm1q_expression_view *)destination->value_or_left);
        copy_words8((unsigned int *)&destination->type_header, (unsigned int *)&saved_type);
      }
    }
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      strip_operators((ccm1q_expression_view *)expression->value_or_left);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
      {
        strip_operators((ccm1q_expression_view *)expression->high_word_or_right);
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
          strip_operators((ccm1q_expression_view *)expression->third_or_mode);
      }
    }
  }
}
