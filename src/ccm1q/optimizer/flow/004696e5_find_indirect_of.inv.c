/* Inverse of find_indirect_of (004696e5), from its code: an indirection (19) of the size
   (class_size_bytes of its class) whose operand is an indirection of a node whose +0x0c is
   the symbol gives 1; an indirection whose operand's +0x0c is it gives 2; *out it; else
   the search goes on (left, right but for unary ones, third for 96/97; *out 0), leaves 0.
   So the value and *out are read by the same search (inv_find_indirect_of_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_indirect[98] __asm__("DAT_004bd5a0");
extern int __cdecl backend_type_class_indirect(const void *header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes_indirect(int type_class) __asm__("FUN_004863f0");

static int search(const InvNode *node, unsigned int symbol, int size, const InvNode **out, int depth)
{
  int op, f, v;
  if ( !node || depth > 4096 )
    return 0;
  op = (signed char)node->opcode_0a;
  if ( op == 19 && class_size_bytes_indirect(backend_type_class_indirect(node)) == size )
  {
    const InvNode *operand = (const InvNode *)node->left_1c;
    if ( operand->opcode_0a == 19 && *(const unsigned int *)((const unsigned char *)operand->left_1c + 12) == symbol )
      return *out = node, 1;
  }
  if ( op == 19 && *(const unsigned int *)((const unsigned char *)node->left_1c + 12) == symbol )
    return *out = node, 2;
  *out = 0;
  f = backend_opcode_class_flags_indirect[op];
  if ( f & 0x10 )
    return 0;
  if ( (v = search((const InvNode *)node->left_1c, symbol, size, out, depth + 1)) )
    return v;
  if ( !(f & 0x20) && (v = search((const InvNode *)node->right_20, symbol, size, out, depth + 1)) )
    return v;
  if ( (op == 96 || op == 97) && (v = search((const InvNode *)node->third_24, symbol, size, out, depth + 1)) )
    return v;
  return 0;
}

int inv_find_indirect_of_holds(const InvNode *node, unsigned int symbol, int size, int value, const void *out)
{
  const InvNode *got = 0;
  int v = node ? search(node, symbol, size, &got, 0) : 0;
  return v == value && (!node || (const void *)got == out);
}
