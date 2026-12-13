#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl integer_kind_code(SdsTypeHeader *type_header);
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern short ccm_type_widths[];
extern void __cdecl round_node_float_constant(SdsExpression *node);
extern int __cdecl ccm_header_is_floating(unsigned char *);
void __cdecl normalize_constant(SdsExpression *node);

void __cdecl normalize_constant(SdsExpression *node)
{
  int integer_kind;

  if ( node->opcode == EXPR_CONSTANT && (node->flags & 8) == 0 )
  {
    integer_kind = integer_kind_code(&node->type_header);
    if ( integer_kind )
    {
      node->value_or_left = fold_to_width(node->value_or_left, 8 * ccm_type_widths[integer_kind & 0xF], (integer_kind & 0x20) == 0);
    }
    else if ( ccm_header_is_floating(node) )
    {
      if ( ccm_type_widths[node->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK] == 4 )
        round_node_float_constant(node);
    }
  }
}
