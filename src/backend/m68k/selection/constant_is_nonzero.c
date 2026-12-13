#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl header_is_scalar(SdsTypeHeader *type_header);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl nonzero(unsigned int *);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern short long_type_width;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size);
int __cdecl constant_is_nonzero(int node_address);

int __cdecl constant_is_nonzero(int node_address)
{
  int pointer_class;
  int long_bytes;
  unsigned int constant_word;
  SdsExpression *node = (SdsExpression *)node_address;
  SdsTypeHeader *type_header = &node->type_header;

  if ( node->opcode != EXPR_CONSTANT || (node->flags & 8) != 0 || !header_is_scalar(type_header) )
    return 0;
  if ( ccm_header_is_integer(type_header) )
    return node->value_or_left != 0;
  if ( !header_is_pointer(type_header) )
  {
    unsigned int words[] = {node->value_or_left, node->high_word_or_right};
    return nonzero(words);
  }
  constant_word = node->value_or_left;
  long_bytes = long_type_width;
  pointer_class = backend_type_class(type_header);
  fold_pointer_constant(&constant_word, pointer_class, long_bytes);
  return constant_word != 0;
}
