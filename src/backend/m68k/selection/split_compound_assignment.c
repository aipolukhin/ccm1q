#include "compiler_abi.h"
#include "compiler_operators.h"

int header_is_bit_field(unsigned char *header);
int header_is_arithmetic(SdsTypeHeader *header);
int header_is_pointer(SdsTypeHeader *header);
int backend_type_class(SdsTypeHeader *header);
extern char backend_normalized_opcodes[];
SdsExpression *backend_clone_expression_form(ccm1q_expression_view *tree, int tracking_mode);
unsigned int make_binary_expression(int opcode, int left, int right);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *type);
int crunch(SdsExpression *node, SdsInstructionRule *rule, int flags, int *jump_pair,
           int context_opcode, int *context_operand);

int split_compound_assignment(int assignment_address)
{
  SdsExpression *assignment = (SdsExpression *)assignment_address;
  int opcode = (signed char)assignment->opcode;
  unsigned short category = backend_opcode_class_flags[opcode];
  if (!(category & EXPR_CLASS_BINARY) || !(category & EXPR_CLASS_ASSIGNMENT))
    return 0;

  SdsExpression *left = (SdsExpression *)assignment->value_or_left;
  SdsExpression *right = (SdsExpression *)assignment->high_word_or_right;
  if ((opcode == EXPR_SHIFT_RIGHT_ASSIGN || opcode == EXPR_SHIFT_LEFT_ASSIGN) &&
      !header_is_bit_field(&left->type_header.kind_qualifiers))
    return 0;
  if (!header_is_arithmetic(&left->type_header) && !header_is_pointer(&left->type_header))
    return 0;
  if (!header_is_arithmetic(&right->type_header))
    return 0;
  int right_class = backend_type_class(&right->type_header);
  if (right_class == backend_type_class(&left->type_header))
    return 0;

  int plain_opcode;
  for (plain_opcode = 0; plain_opcode < EXPRESSION_OPCODE_COUNT; ++plain_opcode) {
    if (plain_opcode != EXPR_MULTIPLY_BYTES && plain_opcode != EXPR_MULTIPLY_WORDS &&
        backend_normalized_opcodes[plain_opcode] == opcode)
      break;
  }
  if (plain_opcode == EXPRESSION_OPCODE_COUNT)
    return 0;

  SdsExpression *left_copy = backend_clone_expression_form((ccm1q_expression_view *)left, 0);
  SdsTypeHeader left_type = left->type_header;
  SdsExpression *operation = (SdsExpression *)make_binary_expression(plain_opcode, (int)left_copy, (int)right);
  right = backend_convert_expression_type(operation, &left_type);
  assignment->opcode = EXPR_ASSIGN;
  assignment->high_word_or_right = (unsigned int)right;
  crunch(assignment, 0, 16, 0, 0, 0);
  return 1;
}
