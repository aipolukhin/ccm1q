#include "compiler_abi.h"
#include "compiler_operators.h"

int lib_fputs(const char *text, FILE *stream);
int lib_fputc(int character, FILE *stream);
extern char expression_open_parenthesis[];
char *rule_kind_name(int);
int lib_fprintf(FILE *const stream, const char *const format, ...);
extern char binary_operator_format[];
extern char expression_close_parenthesis[];
extern char conditional_open_parenthesis[];
extern char conditional_then_separator[];
extern char conditional_else_separator[];
extern char conditional_close_parenthesis[];
char *operator_name(int opcode, int flags, int variant);
extern char unary_operator_format[];
extern char str_enone[];
extern char str_econd[];
extern char *branch_condition_names[];
char *constant_text(char *buffer, SdsTypeHeader *type_header, int);
extern char expression_variable_format[];
extern char str_ereg_unchosen[];
char *ccm_register_text(unsigned char);
extern char pc_relative_operand_prefix[];
unsigned char *ccm_symbol_text(int);
extern char symbol_addend_format[];
extern char stack_value_text[];
char *hex_byte_text(char *buffer, int);

void print_expression_tree(FILE *stream, SdsExpression *node)
{
  char buffer[32];

  if ( !node )
    return;

  int opcode = (signed char)node->opcode;
  unsigned int operand_class = (unsigned char)backend_opcode_class_flags[opcode];
  if ( operand_class & EXPR_CLASS_BINARY )
  {
    lib_fputs(expression_open_parenthesis, stream);
    print_expression_tree(stream, (SdsExpression *)node->value_or_left);
    lib_fprintf(stream, binary_operator_format, rule_kind_name(opcode));
    print_expression_tree(stream, (SdsExpression *)node->high_word_or_right);
    lib_fputs(expression_close_parenthesis, stream);
  }
  else if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    lib_fputs(conditional_open_parenthesis, stream);
    print_expression_tree(stream, (SdsExpression *)node->value_or_left);
    lib_fputs(conditional_then_separator, stream);
    print_expression_tree(stream, (SdsExpression *)node->high_word_or_right);
    lib_fputs(conditional_else_separator, stream);
    print_expression_tree(stream, (SdsExpression *)node->flags_or_third);
    lib_fputs(conditional_close_parenthesis, stream);
  }
  else if ( operand_class & EXPR_CLASS_UNARY )
  {
    lib_fprintf(stream, unary_operator_format, operator_name(opcode, node->flags, node->flags_or_third));
    print_expression_tree(stream, (SdsExpression *)node->value_or_left);
  }
  else
  {
    switch ( opcode )
    {
      case EXPR_VOID:
        lib_fputs(str_enone, stream);
        break;
      case EXPR_CONDITION_CODES:
        lib_fputs(str_econd, stream);
        if ( node->value_or_left )
          lib_fputs(branch_condition_names[node->value_or_left], stream);
        else
          lib_fputc('0', stream);
        break;
      case EXPR_CONSTANT:
        constant_text(buffer, &node->type_header, 0);
        lib_fputs(buffer, stream);
        break;
      case EXPR_VARIABLE:
        lib_fprintf(stream, expression_variable_format, ((const SdsSymbol *)node->value_or_left)->name);
        break;
      case EXPR_REGISTER:
        if ( (int)node->value_or_left == -1 )
          lib_fputs(str_ereg_unchosen, stream);
        else
          lib_fputs(ccm_register_text(node->value_or_left), stream);
        break;
      case EXPR_PC_RELATIVE_SYMBOL:
        lib_fputs(pc_relative_operand_prefix, stream);
        /* Fall through to the common symbol spelling. */
      case EXPR_SYMBOL:
        lib_fputc('_', stream);
        lib_fputs((const char *)ccm_symbol_text(node->value_or_left), stream);
        if ( (int)node->high_word_or_right >= 0 )
          lib_fputc('+', stream);
        lib_fprintf(stream, symbol_addend_format, node->high_word_or_right);
        break;
      case EXPR_NO_VALUE:
        lib_fputs(stack_value_text, stream);
        break;
      default:
        lib_fputs(hex_byte_text(buffer, opcode), stream);
        break;
    }
  }
}
