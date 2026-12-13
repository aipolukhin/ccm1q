/* Weigh expressions that can be shared within the current block. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"
#include "compiler_operators.h"

extern SdsSubexpressionOccurrence *__cdecl note_subexpression(SdsExpression *expression, int weight);
extern int __cdecl scan_exp(SdsExpression *expression);

extern int __cdecl ispvol(int type_header_address);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern char __cdecl ccm_template_error(char *message);
extern char str_scan_exp[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);

int __cdecl scan_exp(SdsExpression *expression)
{
  if (!expression)
    return 0;

  int opcode = (signed char)expression->opcode;
  int flags = backend_opcode_class_flags[opcode];
  int left_weight = 0;
  int right_weight = 0;

  if (flags & 0x10)
  {
    switch (expression->opcode)
    {
      case EXPR_VARIABLE:
        if (((SdsSymbol *)expression->value_or_left)->flags & 0x400)
          left_weight = -1;
        break;
      case EXPR_REGISTER:
      case EXPR_SYMBOL:
      case 13:
        left_weight = -1;
        break;
    }
  }
  else if (flags & 0x20)
  {
    SdsExpression *operand = (SdsExpression *)expression->value_or_left;
    left_weight = opcode == EXPR_INDIRECTION && ispvol((int)operand) ? -1 : scan_exp(operand);
    if (opcode == EXPR_INDIRECTION && left_weight == 3 && operand->opcode == EXPR_ADD)
    {
      SdsExpression *offset = (SdsExpression *)operand->value_or_left;
      SdsExpression *variable = (SdsExpression *)operand->high_word_or_right;
      if (offset->opcode != EXPR_CONSTANT)
      {
        variable = offset;
        offset = (SdsExpression *)operand->high_word_or_right;
      }
      if (offset->opcode == EXPR_CONSTANT && variable->opcode == EXPR_VARIABLE)
      {
        SdsSymbol *symbol = (SdsSymbol *)variable->value_or_left;
        int symbol_type_class = backend_type_class(&symbol->type_header);
        if (symbol_type_class != backend_type_class(&expression->type_header))
          left_weight = 1;
      }
    }
  }
  else if (flags & 0x40)
  {
    right_weight = scan_exp((SdsExpression *)expression->high_word_or_right);
    SdsExpression *left = (SdsExpression *)expression->value_or_left;
    if (flags & 0x84)
    {
      if (left->opcode == EXPR_INDIRECTION)
        scan_exp((SdsExpression *)left->value_or_left);
      left_weight = -1;
    }
    else
    {
      left_weight = scan_exp(left);
    }
  }
  else if (opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS)
  {
    left_weight = -1;
  }
  else
  {
    ccm_template_error(str_scan_exp);
    __builtin_unreachable();
  }

  if (left_weight == -1 || right_weight == -1 ||
      ccm_qualifier_test(&expression->type_header, 0x80u, 2u) ||
      header_is_function(&expression->type_header) ||
      (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) || opcode == EXPR_PUSH_ARGUMENT || opcode == EXPR_COMMA_KEEP_OPERANDS)
    return -1;

  int expression_weight = (int)((unsigned int)right_weight + (unsigned int)left_weight + 1u);
  if (expression_weight > 3)
    note_subexpression(expression, expression_weight);
  return expression_weight;
}
