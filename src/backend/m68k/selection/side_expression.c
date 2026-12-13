#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_listing.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char str_0x00[];
int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char expression_type_comment_prefix[];
int print_hex_word(FILE *Stream, int);
extern char str_s[];
extern char side_expression_label[];
extern char expression_type_comment_separator[];
extern char str_side_expression[];
unsigned int hex_text_slot_b(int);
int dump_type_line(SdsTypeHeader *type, int indent, FILE *stream, const char *symbol);
extern char conditional_type_dump_then[];
extern char conditional_type_dump_else[];
unsigned int hex_text_slot_c(unsigned int);
int lib_flsbuf(int Ch, FILE *File);
char *hex_byte_text(char *Buffer, int);
void side_expression(SdsExpression *tree, int indent, FILE *stream)
{
  if ( !tree )
  {
    lib_fputs(str_0x00, stream);
    return;
  }
  if ( tree->pending_effects )
  {
    SdsExpression *effects = (SdsExpression *)tree->pending_effects;
    tree->pending_effects = 0;
    side_expression(tree, indent + 2, stream);
    tree->pending_effects = (unsigned int)effects;
    lib_fprintf(stream, expression_type_comment_prefix);
    print_hex_word(stream, (int)tree);
    lib_fprintf(stream, str_s, side_expression_label, indent + 1, expression_type_comment_separator, str_side_expression);
    side_expression(effects, indent + 2, stream);
    return;
  }

  const unsigned char opcode = tree->opcode;
  if ( backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY )
  {
    side_expression((SdsExpression *)tree->value_or_left, indent + 2, stream);
    const char *text = (const char *)hex_text_slot_b(opcode);
    dump_type_line(&tree->type_header, indent, stream, text);
    side_expression((SdsExpression *)tree->high_word_or_right, indent + 2, stream);
    return;
  }
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    side_expression((SdsExpression *)tree->value_or_left, indent + 2, stream);
    dump_type_line(&tree->type_header, indent, stream, conditional_type_dump_then);
    side_expression((SdsExpression *)tree->high_word_or_right, indent + 2, stream);
    dump_type_line(&tree->type_header, indent, stream, conditional_type_dump_else);
    side_expression((SdsExpression *)tree->flags_or_third, indent + 2, stream);
    return;
  }

  dump_type_line(&tree->type_header, indent, stream, 0);
  int unary = (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0;
  char opcode_text[28];
  const char *text = unary ? (const char *)hex_text_slot_c(opcode) : hex_byte_text(opcode_text, opcode);
  lib_fputs(text, stream);
  if ( --stream->_cnt < 0 )
    lib_flsbuf('\n', stream);
  else
    *stream->_ptr++ = '\n';
  if ( unary )
    side_expression((SdsExpression *)tree->value_or_left, indent + 2, stream);
}
