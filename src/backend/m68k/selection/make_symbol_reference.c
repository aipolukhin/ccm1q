#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern unsigned int __cdecl make_symbol_node(int, SdsTypeHeader *source);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression second_frame_base_node;
extern SdsExpression *__cdecl make_addition_expression(SdsExpression *first, SdsExpression *second);
extern char second_frame_used;
extern SdsExpression base_register_node;
extern char third_frame_used;
SdsExpression *__cdecl make_symbol_reference(int symbol, SdsTypeHeader *type_header, int clear_const);

SdsExpression *__cdecl make_symbol_reference(int symbol, SdsTypeHeader *type_header, int clear_const)
{
  SdsExpression *base_copy;
  SdsExpression *frame_copy;
  SdsExpression *base_symbol;
  SdsExpression *frame_symbol;
  int symbol_node;
  int is_const;
  int is_function;
  char symbol_opcode;

  is_function = header_is_function(type_header);
  is_const = ccm_qualifier_test(type_header, 0x40u, 1u);
  if ( clear_const )
    type_header->kind_qualifiers &= ~CCM1Q_TYPE_CONST;
  if ( !third_frame_used || is_const || is_function )
  {
    if ( second_frame_used && is_const )
    {
      frame_symbol = (SdsExpression *)make_symbol_node(symbol, type_header);
      frame_copy = backend_copy_expression_node(&second_frame_base_node);
      return make_addition_expression(frame_copy, frame_symbol);
    }
    else
    {
      if ( compiler_options.pc_relative_functions && is_function || compiler_options.pc_relative_constants && is_const || compiler_options.pc_relative_writable_data && !is_const && !is_function )
        symbol_opcode = 13;
      else
        symbol_opcode = 12;
      symbol_node = make_symbol_node(symbol, type_header);
      *(unsigned char *)(symbol_node + 10) = symbol_opcode;
    }
  }
  else
  {
    base_symbol = (SdsExpression *)make_symbol_node(symbol, type_header);
    base_copy = backend_copy_expression_node(&base_register_node);
    return make_addition_expression(base_copy, base_symbol);
  }
  return (SdsExpression *)symbol_node;
}
