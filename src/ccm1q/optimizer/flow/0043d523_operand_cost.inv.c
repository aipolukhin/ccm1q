/* Inverse of operand_cost (0043d523), from its code: the node's leaf class
   (leaf_operand_class: the payload output 0 first, the leaf's +0x1c for a VARIABLE of class
   19 or a 12/13 entry of 16/17); -2: for an operator is_opc takes, its left's cost (under
   the payload output) plus the pair DAT_004a4c10/14, a binary one's right's too (no payload
   output once one is written), the value 16; another -2 (the cost not written); -1 the
   pair 0, another class the table DAT_004a4b70's pair, the value the class.  The node is
   not changed but the symbols' marks.  So the value, the payload and the cost are read by
   the same rule (the classes by inv_leaf_operand_class_value, the operators by
   inv_is_opc_holds): 1 when they are the call's (the cost any for -2), 0 not
   (inv_operand_cost_value: the value, payload and cost so read). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int opc_cost_first __asm__("DAT_004a4c10");
extern int opc_cost_second __asm__("DAT_004a4c14");
extern int class_costs[42] __asm__("DAT_004a4b70");
extern char backend_opcode_class_flags_cost[98] __asm__("DAT_004bd5a0");

static int cost(const InvNode *node, int has_payload, unsigned int *payload, int *first, int *second, int depth)
{
  int mark, c, f, s, f2, s2;
  if ( !node || depth > 256 )
    return -3;
  c = inv_leaf_operand_class_value(node, &mark);
  if ( has_payload )
    *payload = (c == 19 && node->opcode_0a == 9) || ((c == 16 || c == 17) && (node->opcode_0a == 12 || node->opcode_0a == 13)) ? node->left_1c : 0;
  if ( c == -2 )
  {
    if ( inv_is_opc_holds(node->opcode_0a, 1) != 1 )
      return -2;
    if ( (c = cost((const InvNode *)node->left_1c, has_payload, payload, &f, &s, depth + 1)) < -1 )
      return c;
    f += opc_cost_first, s += opc_cost_second;
    if ( !(backend_opcode_class_flags_cost[(signed char)node->opcode_0a] & 0x20) )
    {
      int right_payload = has_payload && !*payload;
      if ( (c = cost((const InvNode *)node->right_20, right_payload, payload, &f2, &s2, depth + 1)) < -1 )
        return c;
      f += f2, s += s2;
    }
    *first = f, *second = s;
    return 16;
  }
  if ( c == -1 )
    *first = 0, *second = 0;
  else if ( c >= 0 && c < 21 )
    *first = class_costs[2 * c], *second = class_costs[2 * c + 1];
  else
    return -3;
  return c;
}

int inv_operand_cost_holds(const InvNode *node, int has_payload, unsigned int payload, const int *cost_pair, int value)
{
  unsigned int p = 0;
  int f = 0, s = 0, v = cost(node, has_payload, &p, &f, &s, 0);
  if ( v == -3 )
    return -1;
  if ( v != value || (has_payload && p != payload) )
    return 0;
  return v == -2 || (cost_pair[0] == f && cost_pair[1] == s);
}

/* the value, payload and cost the call gives (the same rule): the value, -3 unmodelled */
int inv_operand_cost_value(const InvNode *node, int has_payload, unsigned int *payload, int *cost_pair)
{
  unsigned int p = 0;
  int f = 0, s = 0, v = cost(node, has_payload, &p, &f, &s, 0);
  if ( has_payload )
    *payload = p;
  if ( v != -2 && v != -3 )
    cost_pair[0] = f, cost_pair[1] = s;
  return v;
}
