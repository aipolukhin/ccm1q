#include "compiler_abi.h"
#include "compiler_operators.h"
extern char negate_operator_text[];
extern char complement_operator_text[];
extern char logical_not_operator_text[];
extern char boolean_conversion_operator_text[];
extern char indirection_operator_text[];
extern char address_of_operator_text[];
extern char str_ecast[];
extern char negate_in_place_operator_text[];
extern char complement_in_place_operator_text[];
extern char str_ecasteq[];
extern char *__cdecl hex_byte_text(char *buffer, int byte_value);
extern char operator_hex_buffer[24];
char *__cdecl operator_name(int operator_opcode, int node_flags, int operator_variant);

char *__cdecl operator_name(int operator_opcode, int node_flags, int operator_variant)
{
  char *name;

  switch ( operator_opcode )
  {
    case EXPR_NEGATE:
      name = negate_operator_text;
      break;
    case EXPR_COMPLEMENT:
      name = complement_operator_text;
      break;
    case EXPR_LOGICAL_NOT:
      if ( operator_variant )
        name = logical_not_operator_text;
      else
        name = boolean_conversion_operator_text;
      break;
    case EXPR_INDIRECTION:
      name = indirection_operator_text;
      break;
    case EXPR_ADDRESS_OF:
      name = address_of_operator_text;
      break;
    case EXPR_CONVERT:
      name = str_ecast;
      break;
    case EXPR_NEGATE_IN_PLACE:
      name = negate_in_place_operator_text;
      break;
    case EXPR_COMPLEMENT_IN_PLACE:
      name = complement_in_place_operator_text;
      break;
    case EXPR_EXTEND_IN_PLACE:
      name = str_ecasteq;
      break;
    default:
      name = hex_byte_text(operator_hex_buffer, operator_opcode);
      break;
  }
  return name;
}
