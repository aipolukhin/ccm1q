/* Inverse of ccm_walk_temporary_register_nodes (00420edd), from its code: the tree in
   preorder (leaf classes 0x10 have no children, unary 0x20 no right, 96/97 a third); a REG
   node of a register (not -1) whose mask misses registers_taken gets the callback, with the
   flag given (the root's from the caller, a left child of an ASSIGN 1, else 0).  So for the
   tree and the calls: they are the REG candidates in order that the taken mask misses —
   it misses the called ones' masks (*free) and meets each candidate's not called (hits);
   the root's flag when the root was called (else any).  0 when the calls are not such. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_temporary[98] __asm__("DAT_004bd5a0");
extern unsigned int register_masks_temporary_walk[24] __asm__("DAT_004bc490");

static int candidates(InvNode *node, int flag, InvNode **nodes, int *flags, int n, int max)
{
  int opcode, f;
  if ( !node || n >= max )
    return n;
  opcode = (signed char)node->opcode_0a;
  if ( opcode == 10 && (int)node->left_1c != -1 )
    nodes[n] = node, flags[n] = flag, ++n;
  f = backend_opcode_class_flags_temporary[opcode];
  if ( !(f & 0x10) )
  {
    n = candidates((InvNode *)node->left_1c, opcode == 51, nodes, flags, n, max);
    if ( !(f & 0x20) )
      n = candidates((InvNode *)node->right_20, 0, nodes, flags, n, max);
    if ( opcode == 96 || opcode == 97 )
      n = candidates((InvNode *)node->third_24, 0, nodes, flags, n, max);
  }
  return n;
}

int inv_ccm_walk_temporary_register_nodes(InvNode *tree, InvNode *const *called, const int *called_flags, int count, InvTemporaryWalk *w)
{
  static InvNode *nodes[512];
  static int flags[512];
  int n = candidates(tree, -1, nodes, flags, 0, 512), k, c = 0;
  memset(w, 0, sizeof(*w));
  w->root_flag = -1;
  for ( k = 0; k < n; ++k )
  {
    unsigned int mask = register_masks_temporary_walk[nodes[k]->left_1c];
    if ( c < count && called[c] == nodes[k] )
    {
      if ( flags[k] < 0 )
        w->root_flag = called_flags[c];
      else if ( flags[k] != called_flags[c] )
        return 0;
      w->free |= mask, ++c;
    }
    else if ( w->hits < INV_TEMPORARY_HITS )
      w->hit[w->hits++] = mask;
    else
      return 0;
  }
  return c == count;
}

int inv_ccm_walk_temporary_register_nodes_holds(const InvTemporaryWalk *w, unsigned int taken, int root_flag)
{
  int k;
  if ( taken & w->free )
    return 0;
  for ( k = 0; k < w->hits; ++k )
    if ( !(taken & w->hit[k]) )
      return 0;
  return w->root_flag < 0 || w->root_flag == root_flag;
}
