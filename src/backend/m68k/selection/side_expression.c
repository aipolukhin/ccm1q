#include "compiler_abi.h"
#include "driver_streams.h"
#include "listing_text.h"
#include "stream_io.h"
#include "compiler_operators.h"
#include "expression_listing.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_0x00[];
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char expression_type_comment_prefix[];
extern char str_s[];
extern char side_expression_label[];
extern char expression_type_comment_separator[];
extern char str_side_expression[];
int dump_type_line(const SdsExpression *node, int indent, FILE *stream, const char *symbol);
extern char conditional_type_dump_then[];
extern char conditional_type_dump_else[];
static void print_expression_value(const SdsExpression *tree, int indent, FILE *stream)
{
  const unsigned char opcode = tree->opcode;
  if ( backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY )
  {
    side_expression(tree->left_operand, indent + 2, stream);
    const char *text = hex_text_slot_b(opcode);
    dump_type_line(tree, indent, stream, text);
    side_expression(tree->right_operand, indent + 2, stream);
    return;
  }
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    side_expression(tree->left_operand, indent + 2, stream);
    dump_type_line(tree, indent, stream, conditional_type_dump_then);
    side_expression(tree->right_operand, indent + 2, stream);
    dump_type_line(tree, indent, stream, conditional_type_dump_else);
    side_expression(tree->third_operand, indent + 2, stream);
    return;
  }

  dump_type_line(tree, indent, stream, 0);
  int unary = (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0;
  char opcode_text[28];
  const char *text = unary ? hex_text_slot_c(opcode) : hex_byte_text(opcode_text, opcode);
  lib_fputs(text, stream);
  stream_write_byte(stream, '\n');
  if ( unary )
    side_expression(tree->left_operand, indent + 2, stream);
}

void side_expression(const SdsExpression *tree, int indent, FILE *stream)
{
  if (!tree) {
    lib_fputs(str_0x00, stream);
    return;
  }
  if (!tree->effects_before_value) {
    print_expression_value(tree, indent, stream);
    return;
  }

  print_expression_value(tree, indent + 2, stream);
  lib_fprintf(stream, expression_type_comment_prefix);
  print_debug_address(stream, tree);
  lib_fprintf(stream, str_s, side_expression_label, indent + 1,
              expression_type_comment_separator, str_side_expression);
  side_expression(tree->effects_before_value, indent + 2, stream);
}
