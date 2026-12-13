#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

int header_is_pointer(SdsTypeHeader *type_header);
int ccm_header_is_integer(SdsTypeHeader *type_header);
int fits_unsigned(int, int);
int fits_signed(int, int);
int ccm_source_lookup(SdsSourceVariableAnalysis *source_variable, int require_register_lookup, int force_policy);
extern int frame_register;
extern char second_frame_used;
extern int second_frame_register;
extern char third_frame_used;
extern int third_frame_register;
int backend_type_class(SdsTypeHeader *type_header);
int leaf_operand_class(SdsExpression *node, void **payload_output)
{
  int result;
  int type_class;
  const SdsSymbol *entry;
  signed char opcode;
  int register_value;

  if ( payload_output )
    *payload_output = 0;
  opcode = node->opcode;
  if ( !compiler_options.promote_expressions_to_registers || (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    return -2;
  switch ( opcode )
  {
    case EXPR_CONSTANT:
      if ( (node->flags & EXPR_STACK_OFFSET) != 0 )
      {
        result = -2;
      }
      else if ( compiler_options.allow_wide_literal_operands )
      {
        result = -1;
      }
      else if ( ccm_header_is_integer(&node->type_header)
             && ((node->type_header.kind_qualifiers & CCM1Q_TYPE_UNSIGNED)
                  ? fits_unsigned(node->value_or_left, 16)
                  : fits_signed(node->value_or_left, 16)) )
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
      ((SdsSourceVariableAnalysis *)node->value_or_left)->flags |= SDS_SYMBOL_ANALYZED_OPERAND;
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
      entry = (const SdsSymbol *)node->value_or_left;
      if ( !entry->generated_label || (entry->flags & SDS_SYMBOL_HAS_TYPE_RECORD) && entry->name[0] )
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
