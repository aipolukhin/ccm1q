#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl fits_unsigned(int, int);
extern int __cdecl fits_signed(int, int);
extern int __cdecl ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern int frame_register;
extern char second_frame_used;
extern int second_frame_register;
extern char third_frame_used;
extern int third_frame_register;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
int __cdecl leaf_operand_class(SdsExpression *node, void **payload_output);

int __cdecl leaf_operand_class(SdsExpression *node, void **payload_output)
{
  int result;
  int type_class;
  unsigned int entry;
  signed char opcode;
  unsigned int register_value;

  if ( payload_output )
    *payload_output = 0;
  opcode = node->opcode;
  if ( !compiler_options.promote_expressions_to_registers || (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    return -2;
  switch ( opcode )
  {
    case EXPR_CONSTANT:
      if ( (node->flags & 8) != 0 )
      {
        result = -2;
      }
      else if ( compiler_options.allow_wide_literal_operands )
      {
        result = -1;
      }
      else if ( ccm_header_is_integer(&node->type_header)
             && ((int (__cdecl *)(int, int))((char *)fits_unsigned
                                            + (((char *)fits_signed
                                              - (char *)fits_unsigned)
                                             & (((node->type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0) - 1))))(
                  node->value_or_left,
                  16) )
      {
        result = -1;
      }
      else if ( !header_is_pointer(&node->type_header) || node->value_or_left )
      {
        result = 16;
      }
      else
      {
        result = -1;
      }
      break;
    case EXPR_VARIABLE:
      if ( ccm_source_lookup((SdsSourceVariableAnalysis *)node->value_or_left, 1, 0) )
        return -2;
      if ( payload_output )
        *payload_output = (void *)node->value_or_left;
      *(unsigned int *)(node->value_or_left + 8) |= 0x800000u;
      result = 19;
      break;
    case EXPR_REGISTER:
      register_value = node->value_or_left;
      if ( frame_register != register_value
        && (!second_frame_used || second_frame_register != register_value)
        && (!third_frame_used || third_frame_register != register_value) )
      {
        return -2;
      }
      result = -1;
      break;
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
      entry = node->value_or_left;
      if ( !*(unsigned int *)(entry + 12) || (*(unsigned char *)(entry + 8) & 0x40) != 0 && *(unsigned char *)(entry + 48) )
      {
        if ( payload_output )
          *payload_output = (void *)node->value_or_left;
        type_class = backend_type_class(&node->type_header);
        if ( type_class >= 20 && type_class <= 21 )
          result = 17;
        else
          result = 16;
      }
      else
      {
        result = -2;
      }
      break;
    default:
      return -2;
  }
  return result;
}
