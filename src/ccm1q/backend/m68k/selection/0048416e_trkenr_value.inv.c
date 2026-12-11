/* Inverse of trkenr_value (0048416e), from its code: a register node (else the "trkenr"
   internal error, which exits: -1) has its register and type; the reuse entries are walked in
   order for the first of the register whose expression is not a register and whose type is
   compatible (types_compatible of the node's type copy and it); none gives 0; the found one
   (under opt_64 printed by a trap stub: -1) is cloned (backend_clone_expression_form, mode 1)
   and a clone gets the node's type, the value the clone.  So the entries, the trace (the
   compatibility tests with the copy's words, the clone's pre-order record) and the clone
   after give the value (inv_trkenr_value_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *reuse_entries_trkenr __asm__("DAT_004bb8a8");
extern char opt_64_trkenr __asm__("DAT_004be6a4");
int inv_trkenr_value_member(const unsigned char *register_node, const unsigned char *value, const InvDriverCall *calls, int count)
{
  const unsigned int *entry, *node_words = (const unsigned int *)register_node;
  const unsigned char *expression = 0;
  int node_register, k = 0;
  if ( register_node[10] != 10 )
    return -1;
  node_register = *(const int *)(register_node + 28);
  for ( entry = reuse_entries_trkenr; entry && !expression; entry = (const unsigned int *)entry[0] )
  {
    const unsigned char *candidate = (const unsigned char *)entry[3];
    if ( *(const short *)(entry + 2) != node_register || candidate[10] == 10 )
      continue;
    if ( k >= count || calls[k].kind != INV_DRIVER_TYPES_COMPATIBLE || calls[k].b != (unsigned int)candidate || calls[k].c != node_words[0]
         || calls[k].d != node_words[1] )
      return 0;
    if ( calls[k++].value )
      expression = candidate;
  }
  if ( !expression )
    return k == count && !value;
  if ( opt_64_trkenr )
    return -1;
  return count == k + 1 && calls[k].kind == INV_DRIVER_CLONE && calls[k].a == (unsigned int)expression && calls[k].b == 1
         && calls[k].value == (unsigned int)value && (!value || !memcmp(value, node_words, 8));
}
