/* Form an identity key from the opcode and the leaf value or child keys. */
#include "compiler_abi.h"
#include "expression_operands.h"

int ccm_template_error(char *message);
extern char str_hashen[];

unsigned int ccm_expression_identity(const SdsExpression *tree)
{
  if ( !tree )
    return 0;

  unsigned int opcode = tree->opcode;
  unsigned int prefix = (opcode << 16) + 256;
  unsigned int opcode_class = backend_opcode_class_flags[opcode];
  if ( opcode_class & EXPR_CLASS_LEAF )
  {
    unsigned int key = prefix + 1;
    switch ( opcode )
    {
      case EXPR_CONSTANT:
      case EXPR_VARIABLE:
      case EXPR_REGISTER:
        key += tree->value_or_left;
        break;
      case EXPR_SYMBOL:
      case EXPR_PC_RELATIVE_SYMBOL:
        key += tree->value_or_left + tree->high_word_or_right;
        break;
      default:
        ccm_template_error(str_hashen);
        break;
    }
    return key;
  }

  unsigned int key = prefix + ccm_expression_identity((const SdsExpression *)tree->value_or_left);
  if ( !(opcode_class & EXPR_CLASS_UNARY) )
    key += ccm_expression_identity((const SdsExpression *)tree->high_word_or_right);
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    key += ccm_expression_identity((const SdsExpression *)tree->flags_or_third);
  return key;
}
