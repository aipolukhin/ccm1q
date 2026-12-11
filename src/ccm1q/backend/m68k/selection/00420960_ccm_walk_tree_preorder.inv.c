/* Inverse of ccm_walk_tree_preorder (00420960), from its code: a node's callback, then
   (unless its class is a leaf, flags 0x10) its left subtree, its right one unless the
   class is unary (0x20), its third for opcodes 96/97; a null subtree visits nothing.  So
   the visits (the nodes' opcodes in order) are a preorder in which every child slot holds
   a subtree or nothing.  The parses are counted over (position, open slots): a null slot
   closes one, the next node fills one and opens its own; at the end the open slots are
   null.  Counts in log10 (glibc libm), members by local choices along them, a stack of
   the open slots giving each node its parent and slot. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_walk[98] __asm__("DAT_004bd5a0");

int inv_ccm_walk_tree_preorder_arity(int opcode)
{
  int flags = backend_opcode_class_flags_walk[opcode];
  if ( flags & 0x10 )
    return 0;
  return 1 + !(flags & 0x20) + (opcode == 96 || opcode == 97);
}

static double log_sum(double a, double b)
{
  double high = a > b ? a : b, low = a > b ? b : a;
  if ( low == -1.0 / 0.0 )
    return high;
  return high + log10(1.0 + exp((low - high) * 2.302585092994046));
}

#define AT(p, i, s) ((p)->count[(i) * (p)->width + (s)])

double inv_ccm_walk_tree_preorder(const signed char *opcodes, int n, InvPreorder *p)
{
  int i, s;
  p->n = n, p->width = 2 * n + 3, p->opcodes = opcodes;
  p->count = malloc(sizeof(double) * (unsigned int)((n + 1) * p->width));
  for ( s = 0; s < p->width; ++s )
    AT(p, n, s) = 0.0;
  for ( i = n - 1; i >= 0; --i )
  {
    int a = inv_ccm_walk_tree_preorder_arity(opcodes[i]);
    AT(p, i, 0) = -1.0 / 0.0;
    for ( s = 1; s < p->width; ++s )
      AT(p, i, s) = log_sum(AT(p, i, s - 1), s - 1 + a < p->width ? AT(p, i + 1, s - 1 + a) : -1.0 / 0.0);
  }
  if ( !n )
    return 0.0;
  return AT(p, 1, inv_ccm_walk_tree_preorder_arity(opcodes[0]));
}

/* a member: parent[i] (-1 the root) and slot[i] (0 left, 1 right, 2 third) per node;
   choose(ctx, log10 count filling, log10 count null) gives 1 to fill */
int inv_ccm_walk_tree_preorder_member(const InvPreorder *p, int (*choose)(void *ctx, double fill, double null_slot), void *ctx, int *parent,
                                      int *slot)
{
  int *stack = malloc(sizeof(int) * 2 * (unsigned int)p->width), top = 0, i = 0, a, k;
  if ( !p->n )
    return free(stack), 1;
  parent[0] = -1, slot[0] = 0;
  for ( a = inv_ccm_walk_tree_preorder_arity(p->opcodes[0]), k = a - 1; k >= 0; --k )
    stack[2 * top] = 0, stack[2 * top + 1] = k, ++top;
  for ( i = 1; i < p->n; )
  {
    double fill, null_slot;
    if ( !top )
      return free(stack), 0;
    a = inv_ccm_walk_tree_preorder_arity(p->opcodes[i]);
    fill = top - 1 + a < p->width ? AT(p, i + 1, top - 1 + a) : -1.0 / 0.0;
    null_slot = AT(p, i, top - 1);
    --top;
    if ( fill > -1.0 / 0.0 && (null_slot == -1.0 / 0.0 || choose(ctx, fill, null_slot)) )
    {
      parent[i] = stack[2 * top], slot[i] = stack[2 * top + 1];
      for ( k = a - 1; k >= 0; --k )
        stack[2 * top] = i, stack[2 * top + 1] = k, ++top;
      ++i;
    }
    else if ( null_slot == -1.0 / 0.0 )
      return free(stack), 0;
  }
  free(stack);
  return 1;
}

/* the given structure (parent, slot per node) is one of the parses */
int inv_ccm_walk_tree_preorder_holds(const InvPreorder *p, const int *parent, const int *slot)
{
  int *stack = malloc(sizeof(int) * 2 * (unsigned int)p->width), top = 0, i, a, k, ok = 1;
  if ( !p->n )
    return free(stack), 1;
  if ( parent[0] != -1 )
    return free(stack), 0;
  for ( a = inv_ccm_walk_tree_preorder_arity(p->opcodes[0]), k = a - 1; k >= 0; --k )
    stack[2 * top] = 0, stack[2 * top + 1] = k, ++top;
  for ( i = 1; i < p->n && ok; ++i )
  {
    while ( top && (stack[2 * (top - 1)] != parent[i] || stack[2 * (top - 1) + 1] != slot[i]) )
      --top;   /* (null slots) */
    if ( !top )
    {
      ok = 0;
      break;
    }
    --top;
    for ( a = inv_ccm_walk_tree_preorder_arity(p->opcodes[i]), k = a - 1; k >= 0; --k )
      stack[2 * top] = i, stack[2 * top + 1] = k, ++top;
  }
  free(stack);
  return ok;
}

void inv_ccm_walk_tree_preorder_free(InvPreorder *p)
{
  free(p->count);
  p->count = 0;
}
