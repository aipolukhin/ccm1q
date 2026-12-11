/* Inverse of tree_has_opcode (00420cdd), from its code: the flag reset, the opcode stored,
   the walk setting it for a node of that opcode.  So for the tree: 1 has the tree's
   opcodes, 0 every other (a value set of the walk's opcodes). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void __cdecl walk_tree_opcode(InvNode *node, void (__cdecl *callback)(InvNode *)) __asm__("FUN_00420960");
static InvValueSet *opcodes_seen;

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

static void __cdecl collect_opcode(InvNode *node)
{
  int opcode = (signed char)node->opcode_0a, k;
  for ( k = 0; k < opcodes_seen->count; ++k )
    if ( opcodes_seen->value[k] == opcode )
      return;
  if ( opcodes_seen->count < INV_VALUES )
    opcodes_seen->value[opcodes_seen->count++] = opcode;
}

int inv_tree_has_opcode(InvNode *tree, int value, InvValueSet *opcodes)
{
  opcodes->count = 0, opcodes->except = !value, opcodes_seen = opcodes;
  walk_tree_opcode(tree, collect_opcode);
  qsort(opcodes->value, (unsigned int)opcodes->count, sizeof(int), compare_ints);
  return opcodes->count < INV_VALUES;
}
