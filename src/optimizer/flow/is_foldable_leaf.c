#include "compiler_abi.h"
#include "fold_analysis.h"
#include "type_queries.h"
#include "compiler_operators.h"

int is_foldable_leaf(const SdsExpression *node)
{
  if ( !node )
    return 0;
  if ( (backend_opcode_class_flags[(signed char)node->opcode] & EXPR_CLASS_LEAF) == 0 )
    return 0;
  switch ( node->opcode )
  {
    case EXPR_CONSTANT:
      return !(node->flags & EXPR_STACK_OFFSET) &&
             (header_is_pointer(&node->type_header) || ccm_header_is_integer(&node->type_header));
    case EXPR_VARIABLE:
    case EXPR_SYMBOL:
    case EXPR_PC_RELATIVE_SYMBOL:
      return 1;
    default:
      return 0;
  }
}
