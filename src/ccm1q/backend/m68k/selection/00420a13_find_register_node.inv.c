/* Inverse of find_register_node (00420a13), from its code: found_register_node reset,
   the wanted register stored, the preorder walk making each REG node of it the found one:
   the last in preorder, or 0.  So for the tree and a result: a REG node gives its
   register (the wanted one); 0 gives every register but those of the tree's REG nodes
   (the walk, with a callback collecting them). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void __cdecl walk_tree_find(InvNode *node, void (__cdecl *callback)(InvNode *)) __asm__("FUN_00420960");
static InvValueSet *collected;

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

static void __cdecl collect_register(InvNode *node)
{
  int value = (int)node->left_1c, k;
  if ( node->opcode_0a != 10 )
    return;
  for ( k = 0; k < collected->count; ++k )
    if ( collected->value[k] == value )
      return;
  if ( collected->count < INV_VALUES )
    collected->value[collected->count++] = value;
}

int inv_find_register_node(InvNode *tree, const InvNode *result, InvValueSet *wanted)
{
  wanted->count = 0;
  if ( result )
  {
    if ( result->opcode_0a != 10 )
      return 0;
    wanted->except = 0, wanted->value[wanted->count++] = (int)result->left_1c;
    return 1;
  }
  wanted->except = 1, collected = wanted;
  walk_tree_find(tree, collect_register);
  qsort(wanted->value, (unsigned int)wanted->count, sizeof(int), compare_ints);
  return wanted->count < INV_VALUES;
}
