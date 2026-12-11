/* Inverse of find_argument_sequence (0045a44b), from its code: the flag *out cleared; no tree
   0; opcode 48 the tree unless its left (+0x1c) has a flagged push (pushes_flagged_40); a
   one-operand class (0x20, DAT_004bd5a0) its left's result and flag; another not binary
   (no 0x40): opcodes 96 and 97 their left's result (its flag dropped), else 0; a binary
   one: its operands' type classes (backend_type_class of +0x1c and +0x20) and
   float_classes_allowed of the opcode and them, refused 0; else (opcode 49: the right
   none) the right's and the left's results and flags: the flag their or, the value the
   left's when the right gave none, the right's when the left gave none, else 0 with the
   flag 1.  Its recursion calls itself directly (not through the label), so the trace holds
   the callees of the whole recursion in call order: the recursion is replayed on it (each
   step taking its calls), a member when it takes the whole trace and gives the value and
   flag (inv_find_argument_sequence_member: 1, or 0; -1 past the depth); each callee's
   value is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opcode_class_flags_argument[98] __asm__("DAT_004bd5a0");
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static const InvDriverCall *expect(int kind, unsigned int a)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a )
    return broken = 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
/* the code's rule on a tree, its callees' values from the trace */
static unsigned int replay(const InvNode *tree, unsigned char *out, int depth)
{
  const InvDriverCall *c, *f, *k1, *k2;
  int opcode, flags;
  unsigned int v4, v6 = 0;
  unsigned char o5 = 0, o7 = 0, dropped;
  *out = 0;
  if ( !tree || broken )
    return 0;
  if ( depth > 10000 )
    return broken = 2, 0;
  opcode = (signed char)tree->opcode_0a, flags = opcode_class_flags_argument[opcode];
  if ( opcode == 48 )
    return (c = expect(INV_DRIVER_PUSHES_FLAGGED, tree->left_1c)) && !c->value ? (unsigned int)tree : 0;
  if ( flags & 0x20 )
    return replay((const InvNode *)tree->left_1c, out, depth + 1);
  if ( !(flags & 0x40) )
    return opcode == 96 || opcode == 97 ? replay((const InvNode *)tree->left_1c, &dropped, depth + 1) : 0;
  if ( !(k1 = expect(INV_DRIVER_TYPE_CLASS, tree->left_1c)) || !(k2 = expect(INV_DRIVER_TYPE_CLASS, tree->right_20))
       || !(f = expect(INV_DRIVER_FLOAT_ALLOWED, (unsigned int)opcode)) || f->b != k1->value || f->c != k2->value )
    return broken = 1, 0;
  if ( !f->value )
    return 0;
  if ( opcode != 49 )
    v6 = replay((const InvNode *)tree->right_20, &o5, depth + 1);
  v4 = replay((const InvNode *)tree->left_1c, &o7, depth + 1);
  *out = o7 | o5;
  if ( !v6 && !o5 )
    return v4;
  if ( !v4 && !o7 )
    return v6;
  *out = 1;
  return 0;
}
int inv_find_argument_sequence_member(const InvNode *tree, unsigned char out, const InvNode *value, const InvDriverCall *calls, int count)
{
  unsigned char got;
  unsigned int v;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  v = replay(tree, &got, 0);
  if ( broken == 2 )
    return -1;
  return !broken && trace_at == count && v == (unsigned int)value && got == out;
}
