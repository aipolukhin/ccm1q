/* Inverse of repl_tree (00404db7), from its code and its own recursion (a direct call: its
   records inline), parsed once in pre-order: each call counts the poll counter (poll_break at
   50 or more: the counter before by inv_reads_volatile_poll_counter over the calls); a node replaced by
   repl_auto (an INDIRECT (19) as the load parent of its address, another node as the address
   with no load parent: its outer record), then by the opcode it has after (class flags 0x10:
   no children; else the left, the right unless 0x20, a conditional's third: each a call, a
   null one too).  So the tree after, the event, the flag and the trace give the calls' count
   (inv_repl_tree_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char backend_opcode_class_flags_tree[98] __asm__("DAT_004bd5a0");

static int replaced(unsigned int event_index, unsigned int node, int allow_direct, const InvDriverCall *calls, int count, int *at, unsigned int *visits)
{
  const InvNode *n = (const InvNode *)node;
  int k = *at, opcode;
  ++*visits;
  if ( !node )
    return 1;
  if ( k >= count || calls[k].kind != INV_DRIVER_REPL_AUTO || calls[k].a != event_index || calls[k].d != (unsigned int)allow_direct )
    return 0;
  if ( calls[k].b ? calls[k].b != node : calls[k].c != node )   /* (an INDIRECT: the load parent, its address before; else the address) */
    return 0;
  *at = ++k;
  opcode = (signed char)n->opcode_0a;
  if ( backend_opcode_class_flags_tree[opcode] & 0x10 )
    return 1;
  if ( !replaced(event_index, n->left_1c, allow_direct, calls, count, at, visits) )
    return 0;
  if ( !(backend_opcode_class_flags_tree[opcode] & 0x20) && !replaced(event_index, n->right_20, allow_direct, calls, count, at, visits) )
    return 0;
  if ( (opcode == 96 || opcode == 97) && !replaced(event_index, n->third_24, allow_direct, calls, count, at, visits) )
    return 0;
  return 1;
}

int inv_repl_tree_member(unsigned int event_index, const void *load_parent, int allow_direct, const InvDriverCall *calls, int count, unsigned int *visits)
{
  int k = 0;
  *visits = 0;
  return replaced(event_index, (unsigned int)load_parent, allow_direct, calls, count, &k, visits) && k == count;
}
