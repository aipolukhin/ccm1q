/* Inverse of variable_owner (00462e88), from its code: the source record's flag 2 (+8) set,
   a VARIABLE node of it (make_variable_node: opcode 9, its +0x1c the record, its type a
   pointer to the record's +0x18), its owner under the flags (ccm_get_expression_owner).
   So the value gives, by the owner's ways: made, its expression that node itself (flag 4)
   or a copy of it, a VARIABLE of the record (inv_make_variable_node); found, a VARIABLE
   owner agreeing with such a node (the node itself lost: one of its opcode, record and
   the type make_pointer_type gives, its fresh table a local one, stands for it); released
   (the value 0, at the ordinal limit; the bucket's agreement read on such a node).  The
   flag before any.
   The ways (inv_ccm_get_expression_owner's), 0 when none. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_entry_count_variable_owner(const InvType *header) __asm__("FUN_00487afe");

/* the record's VARIABLE type, as make_pointer_type makes it (its fresh table here a local
   one: nothing allocated) */
static int variable_type(const unsigned char *symbol, InvType *type)
{
  static int table[2 * 256];
  const InvType *source = (const InvType *)(symbol + 24);
  int n = derivation_entry_count_variable_owner(source);
  type->kind_qualifiers = source->kind_qualifiers, type->derivation_count = (unsigned char)(source->derivation_count + 1);
  if ( !((source->derivation_count || n) && source->derivation_index) )
    return type->derivation_table = source->derivation_table, type->derivation_index = -4, 1;
  if ( n + 2 > 256 )
    return 0;
  type->derivation_table = table, type->derivation_index = 0, table[0] = 4, table[1] = 0;
  if ( source->derivation_count && source->derivation_index < 0 )
  {
    table[2] = -source->derivation_index, table[3] = 0;
    if ( n )
      memcpy(table + 4, source->derivation_table, 8u * (unsigned int)n);
  }
  else if ( n )
    memcpy(table + 2, (const int *)source->derivation_table + 2 * source->derivation_index, 8u * (unsigned int)n);
  return 1;
}

int inv_variable_owner(int flags, const unsigned int *source_record, const unsigned int *value)
{
  const InvNode *expression;
  InvNode node, made;
  InvPointerTypeSource pointed;
  unsigned int entry;
  int ways = 0;
  if ( !(source_record[2] & 2) )
    return 0;
  /* the node the call made (its type as make_pointer_type makes it) */
  memset(&node, 0, sizeof(node)), node.opcode_0a = 9, node.left_1c = (unsigned int)source_record;
  if ( !variable_type((const unsigned char *)source_record, &node.type) )
    return -1;
  if ( !value )
    return inv_ccm_get_expression_owner(&node, flags, source_record, value) & 4;
  /* found: the bucket's first owner agreeing with that node */
  ways |= inv_ccm_get_expression_owner(&node, flags, source_record, value) & 1;
  /* made: the owner's expression that node itself (flag 4) or a copy of it (its type the
     node's own: a pointer to the record's) */
  expression = (const InvNode *)value[3];
  if ( expression && inv_make_variable_node(expression, &entry, &pointed) && entry == (unsigned int)source_record
       && inv_make_pointer_type_source_holds(&pointed, (const InvType *)(source_record + 6)) )
  {
    if ( flags & 4 )
      ways |= inv_ccm_get_expression_owner(expression, flags, source_record, value) & 2;
    else
      made = node, made.type = expression->type, ways |= inv_ccm_get_expression_owner(&made, flags, source_record, value) & 2;
  }
  return ways;
}
