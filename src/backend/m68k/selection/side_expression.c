#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char str_0x00[];
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char expression_type_comment_prefix[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern char str_s[];
extern char ccm1q_ref_text_side[];
extern char expression_type_comment_separator[];
extern char str_side_expression[];
extern unsigned int __cdecl hex_text_slot_b(int);
extern int __cdecl dump_type_line(int, int, FILE *Stream, int);
extern char conditional_type_dump_then[];
extern char conditional_type_dump_else[];
extern unsigned int __cdecl hex_text_slot_c(unsigned int);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern char *__cdecl hex_byte_text(char *Buffer, int);
FILE *__cdecl side_expression(int dumped_node, int indent, FILE *stream);

FILE *__cdecl side_expression(int dumped_node, int indent, FILE *stream)
{
  int opcode_text_slot;
  char *formatted_opcode;
  int pending_list;
  int binary_opcode;
  char opcode_text[28];
  char *unary_text;

  if ( !dumped_node )
    return (FILE *)lib_fputs(str_0x00, stream);
  if ( *(unsigned int *)(dumped_node + 16) )
  {
    pending_list = *(unsigned int *)(dumped_node + 16);
    *(unsigned int *)(dumped_node + 16) = 0;
    side_expression(dumped_node, indent + 2, stream);
    *(unsigned int *)(dumped_node + 16) = pending_list;
    lib_fprintf(stream, expression_type_comment_prefix);
    print_hex_word(stream, dumped_node);
    lib_fprintf(stream, str_s, ccm1q_ref_text_side, indent + 1, expression_type_comment_separator, str_side_expression);
    return side_expression(pending_list, indent + 2, stream);
  }
  else if ( (backend_opcode_class_flags[*(char *)(dumped_node + 10)] & EXPR_CLASS_BINARY) != 0 )
  {
    binary_opcode = *(char *)(dumped_node + 10);
    side_expression(*(unsigned int *)(dumped_node + 28), indent + 2, stream);
    opcode_text_slot = hex_text_slot_b(binary_opcode);
    dump_type_line(dumped_node, indent, stream, opcode_text_slot);
    return side_expression(*(unsigned int *)(dumped_node + 32), indent + 2, stream);
  }
  else if ( *(unsigned char *)(dumped_node + 10) == 96 || *(unsigned char *)(dumped_node + 10) == 97 )
  {
    side_expression(*(unsigned int *)(dumped_node + 28), indent + 2, stream);
    dump_type_line(dumped_node, indent, stream, (int)conditional_type_dump_then);
    side_expression(*(unsigned int *)(dumped_node + 32), indent + 2, stream);
    dump_type_line(dumped_node, indent, stream, (int)conditional_type_dump_else);
    return side_expression(*(unsigned int *)(dumped_node + 36), indent + 2, stream);
  }
  else
  {
    dump_type_line(dumped_node, indent, stream, 0);
    if ( (backend_opcode_class_flags[*(char *)(dumped_node + 10)] & EXPR_CLASS_UNARY) != 0 )
    {
      unary_text = (char *)hex_text_slot_c(*(char *)(dumped_node + 10));
      lib_fputs(unary_text, stream);
      if ( --stream->_cnt < 0 )
        lib_flsbuf(10, stream);
      else
        *stream->_ptr++ = 10;
      return side_expression(*(unsigned int *)(dumped_node + 28), indent + 2, stream);
    }
    else
    {
      formatted_opcode = hex_byte_text(opcode_text, *(char *)(dumped_node + 10));
      lib_fputs(formatted_opcode, stream);
      if ( --stream->_cnt < 0 )
      {
        return (FILE *)lib_flsbuf(10, stream);
      }
      else
      {
        *stream->_ptr++ = 10;
        return stream;
      }
    }
  }
}
