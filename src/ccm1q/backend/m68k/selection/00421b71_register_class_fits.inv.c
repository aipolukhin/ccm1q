/* Inverse of register_class_fits (00421b71), from its code: a register node (opcode 10) has
   the target's and its own type class (backend_type_class); without a direct conversion
   between them (register_class_conversion of its class and the target's) the
   EXTEND_IN_PLACE parent rules (parent_rules_for_opcode_30) are walked in order: the first
   for the target's class whose left rule list matches the node
   (backend_match_operand_rule_list of it, the node, 0, -1, 0) gives 1 when its template is
   empty; any other end 0.  So the node's opcode, the trace (the classes, the conversion, the
   matches' pre-order records) and the table give the value
   (inv_register_class_fits_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *const *parent_rules_for_opcode_30_fits __asm__("DAT_004bd2d8");
int inv_register_class_fits_member(unsigned int target_type, const unsigned char *register_node, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *const *rule_cursor;
  unsigned int target_class;
  int k = 3;
  if ( register_node[10] != 10 )
    return count == 0 && !value;
  if ( count < 3 || calls[0].kind != INV_DRIVER_TYPE_CLASS || calls[0].a != target_type || calls[1].kind != INV_DRIVER_TYPE_CLASS
       || calls[1].a != (unsigned int)register_node || calls[2].kind != INV_DRIVER_REG_CONVERSION || calls[2].a != calls[1].value
       || calls[2].b != calls[0].value )
    return 0;
  target_class = calls[0].value;
  if ( calls[2].value || !parent_rules_for_opcode_30_fits )
    return count == 3 && !value;
  for ( rule_cursor = parent_rules_for_opcode_30_fits; *rule_cursor; ++rule_cursor )
  {
    const unsigned int *rule = *rule_cursor;
    if ( target_class >= 32 || !(rule[0] & 1u << target_class) )
      continue;
    if ( k >= count || calls[k].kind != INV_DRIVER_MATCH_RULES || calls[k].a != rule[2] || calls[k].b != (unsigned int)register_node || calls[k].c
         || calls[k].d != 0xffffffffu || calls[k].e )
      return 0;
    if ( calls[k++].value )
      return k == count && value == !*(const char *)rule[4];
  }
  return k == count && !value;
}
