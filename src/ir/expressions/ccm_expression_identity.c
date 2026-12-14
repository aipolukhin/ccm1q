/* Form an identity key from the opcode and the leaf value or child keys. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"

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
        key += tree->constant_word;
        break;
      case EXPR_VARIABLE:
        key += (unsigned int)tree->symbol;
        break;
      case EXPR_REGISTER:
        key += tree->register_id;
        break;
      case EXPR_SYMBOL:
      case EXPR_PC_RELATIVE_SYMBOL:
        key += (unsigned int)tree->symbol + tree->symbol_addend;
        break;
      default:
        report_internal_error(str_hashen);
        break;
    }
    return key;
  }

  unsigned int key = prefix + ccm_expression_identity(tree->left_operand);
  if ( !(opcode_class & EXPR_CLASS_UNARY) )
    key += ccm_expression_identity(tree->right_operand);
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    key += ccm_expression_identity(tree->third_operand);
  return key;
}
