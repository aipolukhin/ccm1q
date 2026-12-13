#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
int __cdecl is_foldable_leaf(int node_address);

int __cdecl is_foldable_leaf(int node_address)
{
  int result;

  SdsExpression *node = (SdsExpression *)node_address;
  if ( !node )
    return 0;
  if ( (backend_opcode_class_flags[(signed char)node->opcode] & EXPR_CLASS_LEAF) == 0 )
    return 0;
  switch ( node->opcode )
  {
    case EXPR_CONSTANT:
      if ( node->opcode != EXPR_CONSTANT
        || (node->flags & 8) != 0
        || !header_is_pointer(&node->type_header) && !ccm_header_is_integer(&node->type_header) )
      {
        return 0;
      }
      result = 1;
      break;
    case EXPR_VARIABLE:
    case EXPR_SYMBOL:
    case 0xD:
      result = 1;
      break;
    default:
      return 0;
  }
  return result;
}
