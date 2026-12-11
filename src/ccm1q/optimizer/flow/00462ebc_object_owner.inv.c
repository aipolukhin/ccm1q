/* Inverse of object_owner (00462ebc), from its code: a node's owner (its +0xc when set,
   else ccm_get_expression_owner's, kept there) with an access kind and pair
   (set_owner_access): a VARIABLE, or a variable address (is_variable_address: ADD of a CONST
   and a VARIABLE) with a CONST operand (no flag 8) below the entry type's size in bytes
   (class_size_bytes of backend_type_class): the VARIABLE (the node itself, its right or its
   left) under flag 32 and kind 19 for a base code 768 (type_base_code_is_768), else flag 4
   and alias_access_kind, the entry flagged 0x800000 (+8), the pair the table DAT_004a4b70's;
   else with opt_2b a leaf of class (leaf_operand_class) other than -2/-1: the node under
   flag 32 for 19 without opt_29 (else 0), that class and pair; else with opt_2b an operator
   is_opc takes: its operands' costs (operand_cost with their payloads, weighted_cost): the
   heavier right gives kind 18 with the left's cost plus DAT_004a4c10/14 plus the right's
   and the right (the right's payload), the heavier left kind 18 with the right's plus that
   plus the left's and the left, equal ones kind 16 with their sum (a weight 0: the pair
   1, 1), the owner under flag 0; an operand of cost -2 nothing; the value the owner (0 for
   none).  So the value is read by the same rule (the classes, costs and weights by their
   inverses and the code's weighted_cost): the owner kept (way 1, its +0xc before the value)
   or made now (way 2, by inv_ccm_get_expression_owner, its +0xc before 0), its kind and
   pairs so (inv_set_owner_access).  The ways, 0 when the state is not so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int access_pairs_object[42] __asm__("DAT_004a4b70");
extern int opc_cost_first_object __asm__("DAT_004a4c10");
extern int opc_cost_second_object __asm__("DAT_004a4c14");
extern char opt_29_object __asm__("DAT_004be669");
extern char opt_2b_object __asm__("DAT_004be66b");
extern char backend_opcode_class_flags_object[98] __asm__("DAT_004bd5a0");
extern int __cdecl backend_type_class_object(const void *header) __asm__("FUN_00486135");
extern int __cdecl weighted_cost_object(const int *scales, const int *coefficients) __asm__("FUN_0040470d");

/* the kind alias_access_kind gives the symbol */
static int kind_of(const unsigned char *symbol, int kind)
{
  InvValueSet classes;
  int bits;
  inv_alias_access_kind(kind, &bits, &classes);
  if ( bits == 0 ? (symbol[9] & 3) != 0 : bits == 1 ? !(symbol[9] & 1) : (symbol[9] & 3) != 2 )
    return 0;
  return inv_ccm_is_address_register_id_value_set_has(&classes, backend_type_class_object(symbol + 24));
}

/* the entry type's size in bytes (class_size_bytes' sizes by its inverse) */
static int size_of(const unsigned char *entry)
{
  static const int sizes[5] = {1, 2, 4, 8, 0};
  int c = backend_type_class_object(entry + 24), k;
  InvValueSet classes;
  for ( k = 0; k < 4; ++k )
  {
    inv_class_size_bytes(sizes[k], &classes);
    if ( inv_ccm_is_address_register_id_value_set_has(&classes, c) )
      return sizes[k];
  }
  return 0;
}

static int small_constant(const InvNode *node, int size)
{
  return node->opcode_0a == 8 && !(node->flags_08 & 8) && (int)node->left_1c < size;
}

/* the owner: kept (1) or made under the flags of the expression and payload (2) */
static int owner_ways(const InvNode *node, const InvNode *expression, int flags, const void *payload, const unsigned int *value)
{
  int ways = value && node->unknown_0c == (unsigned int)value ? 1 : 0;
  if ( value && node->unknown_0c == (unsigned int)value && (inv_ccm_get_expression_owner(expression, flags, payload, value) & 3) )
    ways |= 2;
  return ways;
}

int inv_object_owner(const InvNode *node, const unsigned int *value)
{
  const InvNode *variable = 0, *expression;
  unsigned int entry = 0;
  int op, kind, ways, mark;
  if ( !node )
    return !value;
  op = (signed char)node->opcode_0a;
  /* a VARIABLE or a variable address with a small CONST operand */
  if ( op == 9 )
    variable = node, entry = node->left_1c;
  else if ( op == 72 && ((const InvNode *)node->left_1c)->opcode_0a == 8 && ((const InvNode *)node->right_20)->opcode_0a == 9 )
    variable = (const InvNode *)node->right_20, entry = variable->left_1c;
  else if ( op == 72 && ((const InvNode *)node->right_20)->opcode_0a == 8 && ((const InvNode *)node->left_1c)->opcode_0a == 9 )
    variable = (const InvNode *)node->left_1c, entry = variable->left_1c;
  if ( variable && op != 9 && inv_is_variable_address_holds(node, 1, entry, &mark) != 1 )
    return 0;
  if ( variable && (op == 9 || small_constant((const InvNode *)node->left_1c, size_of((const unsigned char *)entry))
                    || small_constant((const InvNode *)node->right_20, size_of((const unsigned char *)entry))) )
  {
    int flags;
    const unsigned char *symbol = (const unsigned char *)entry;
    expression = op == 9 ? node : ((const InvNode *)node->right_20)->opcode_0a == 9 ? (const InvNode *)node->right_20 : (const InvNode *)node->left_1c;
    if ( !(((const unsigned int *)symbol)[2] & 0x800000) || !value )
      return 0;
    kind = (signed char)((const unsigned char *)value)[48];
    if ( inv_type_base_code_is_768_holds(symbol + 24, 1) == 1 )
      flags = 32, ways = kind == 19;
    else
      flags = 4, ways = kind >= 0 && kind <= 20 && kind_of(symbol, kind);
    if ( !ways || inv_set_owner_access((const unsigned char *)value, kind, (const unsigned int *)&access_pairs_object[2 * kind], 0, 0) != 1 )
      return 0;
    return owner_ways(node, expression, flags, symbol, value);
  }
  /* a leaf of a class */
  if ( opt_2b_object )
  {
    kind = inv_leaf_operand_class_value(node, &mark);
    if ( kind != -2 && kind != -1 )
    {
      unsigned int payload = (kind == 19 && op == 9) || ((kind == 16 || kind == 17) && (op == 12 || op == 13)) ? node->left_1c : 0;
      if ( !value || inv_set_owner_access((const unsigned char *)value, kind, (const unsigned int *)&access_pairs_object[2 * kind], 0, 0) != 1 )
        return 0;
      return owner_ways(node, node, kind == 19 && !opt_29_object ? 32 : 0, (const void *)payload, value);
    }
  }
  if ( !opt_2b_object || inv_is_opc_holds(node->opcode_0a, 1) != 1 )
    return !value;
  /* an operator: its operands' costs and weights */
  {
    unsigned int left_payload = 0, right_payload = 0;
    int left_cost[2] = {0, 0}, right_cost[2] = {0, 0}, pair[2], v9, v8 = -1, v7, v6 = 0;
    v9 = inv_operand_cost_value((const InvNode *)node->left_1c, 1, &left_payload, left_cost);
    if ( v9 == -3 )
      return -1;
    v7 = weighted_cost_object(0, left_cost);
    if ( !(backend_opcode_class_flags_object[op] & 0x20) )
    {
      if ( (v8 = inv_operand_cost_value((const InvNode *)node->right_20, 1, &right_payload, right_cost)) == -3 )
        return -1;
      v6 = weighted_cost_object(0, right_cost);
    }
    if ( v9 == -2 || v8 == -2 )
      return node->unknown_0c == (unsigned int)value;
    if ( !value )
      return 0;
    if ( v6 > v7 )
    {
      pair[0] = left_cost[0] + opc_cost_first_object + right_cost[0], pair[1] = left_cost[1] + opc_cost_second_object + right_cost[1];
      if ( inv_set_owner_access((const unsigned char *)value, 18, (const unsigned int *)pair, (const InvNode *)node->right_20, (const unsigned int *)right_cost) == 0 )
        return 0;
      return owner_ways(node, node, 0, (const void *)right_payload, value);
    }
    if ( v6 == v7 )
    {
      pair[0] = left_cost[0] + right_cost[0], pair[1] = left_cost[1] + right_cost[1];
      if ( !weighted_cost_object(0, pair) )
        pair[0] = 1, pair[1] = 1;
      if ( inv_set_owner_access((const unsigned char *)value, 16, (const unsigned int *)pair, 0, 0) != 1 )
        return 0;
      return owner_ways(node, node, 0, (const void *)left_payload, value);
    }
    pair[0] = right_cost[0] + opc_cost_first_object + left_cost[0], pair[1] = right_cost[1] + opc_cost_second_object + left_cost[1];
    if ( inv_set_owner_access((const unsigned char *)value, 18, (const unsigned int *)pair, (const InvNode *)node->left_1c, (const unsigned int *)left_cost) == 0 )
      return 0;
    return owner_ways(node, node, 0, (const void *)left_payload, value);
  }
}
