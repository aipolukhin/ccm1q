/* Inverse of scan_exp (00475e0f), from its code: an expression tree's weight for the local
   subexpressions, -1 for none: no node 0; by the opcode's class (DAT_004bd5a0): a leaf
   (0x10) 0, but a variable (9) whose symbol (+0x1c) has flag 0x400 (+8), and opcodes 10,
   12, 13, -1; a one-operand node (0x20) its operand's (an indirection (19) of a volatile
   pointer (ispvol) -1), an indirection of weight 3 through an add (72) of a constant (8)
   and a variable (9) whose type class (backend_type_class of its symbol's type +0x18)
   differs from the node's 1; a binary node (0x40) its right's and, with class bits 0x84
   (an assignment) -1 (an indirection target's address scanned for its notes), else its
   left's; opcodes 96 and 97 -1 (another the template error); then -1 for a part -1, a
   volatile (ccm_qualifier_test 0x80, 2), a function (header_is_function), class bit 2, a
   push (33) or a comma value (50); else the parts' weights plus one, noted when above 3
   (note_subexpression).  Its recursion calls itself directly, so the trace holds the
   callees of the whole recursion: replayed on it, a member when it takes the whole trace
   and gives the value (inv_scan_exp_member: 1, or 0; -1 for the template error or past
   the depth); each callee's value and effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opcode_class_flags_scan[98] __asm__("DAT_004bd5a0");
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static const InvDriverCall *expect(int kind, unsigned int a)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a )
    return broken = broken ? broken : 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
static int replay(const InvNode *node, int depth)
{
  const InvDriverCall *c;
  int opcode, flags, v7 = 0, v8 = 0, weight;
  if ( !node || broken )
    return 0;
  if ( depth > 10000 )
    return broken = 2, 0;
  opcode = (signed char)node->opcode_0a, flags = opcode_class_flags_scan[opcode];
  if ( flags & 0x10 )
  {
    unsigned char op = node->opcode_0a;
    if ( (op == 9 && (((const unsigned int *)node->left_1c)[2] & 0x400)) || op == 10 || op == 12 || op == 13 )
      v7 = -1;
  }
  else if ( flags & 0x20 )
  {
    if ( opcode == 19 && (c = expect(INV_DRIVER_ISPVOL, node->left_1c)) && c->value )
      v7 = -1;
    else
      v7 = replay((const InvNode *)node->left_1c, depth + 1);
    if ( opcode == 19 && v7 == 3 )
    {
      const InvNode *left = (const InvNode *)node->left_1c;
      if ( left->opcode_0a == 72 )
      {
        const InvNode *k = (const InvNode *)left->right_20, *p = (const InvNode *)left->left_1c, *swap;
        if ( p->opcode_0a != 8 )
          swap = k, k = p, p = swap;
        if ( p->opcode_0a == 8 && k->opcode_0a == 9 )
        {
          const InvDriverCall *t1 = expect(INV_DRIVER_TYPE_CLASS, k->left_1c + 24), *t2 = t1 ? expect(INV_DRIVER_TYPE_CLASS, (unsigned int)node) : 0;
          if ( !t1 || !t2 )
            return 0;
          if ( t1->value != t2->value )
            v7 = 1;
        }
      }
    }
  }
  else if ( flags & 0x40 )
  {
    v8 = replay((const InvNode *)node->right_20, depth + 1);
    if ( flags & 0x84 )
    {
      const InvNode *left = (const InvNode *)node->left_1c;
      if ( left->opcode_0a == 19 )
        replay((const InvNode *)left->left_1c, depth + 1);
      v7 = -1;
    }
    else
      v7 = replay((const InvNode *)node->left_1c, depth + 1);
  }
  else if ( opcode == 96 || opcode == 97 )
    v7 = -1;
  else
    return broken = 2, 0;
  if ( broken )
    return 0;
  if ( v7 == -1 || v8 == -1 )
    return -1;
  if ( !(c = expect(INV_DRIVER_QUALIFIER, (unsigned int)node)) || c->b != 0x80 || c->c != 2 )
    return broken = 1, 0;
  if ( c->value )
    return -1;
  if ( !(c = expect(INV_DRIVER_IS_FUNCTION, (unsigned int)node)) )
    return 0;
  if ( c->value || (flags & 2) || opcode == 33 || opcode == 50 )
    return -1;
  weight = v8 + v7 + 1;
  if ( weight > 3 && (!(c = expect(INV_DRIVER_NOTE_SUBEXPRESSION, (unsigned int)node)) || (int)c->b != weight) )
    return broken = 1, 0;
  return weight;
}
int inv_scan_exp_member(const InvNode *tree, int value, const InvDriverCall *calls, int count)
{
  int v;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  v = replay(tree, 0);
  if ( broken == 2 )
    return -1;
  return !broken && trace_at == count && v == value;
}
