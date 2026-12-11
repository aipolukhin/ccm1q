/* Inverse of crunch_node_operands (004250d5), from its code: on a snapshot of the node, an
   addition (72) of a negation (16) becomes a subtraction (73) when its parent rules exist
   (parent_rules_for_opcode_73): the node's opcode set, the negation's place overwritten by
   its operand with the negation's type kept; then a binary node (class flags 0x40) crunches
   its right operand (crunch, no flags, its opcode as context, the snapshot's left word as
   the slot: crunch may replace it), and every node its left operand (the slot's word after)
   with flags 16 unless a unary non-address one (0x20 without 0x84).  So the node after, the
   opcode and the right operand before (and the negation's operand, whose words the right
   operand takes) and the trace (the crunches' pre-order records and node states) give the
   calls; the negation node's other words and its operand's place are lost with it: any
   (inv_crunch_node_operands_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char backend_opcode_class_flags_operands[98] __asm__("DAT_004bd5a0");
extern int parent_rules_for_opcode_73_operands __asm__("DAT_004bd384");
int inv_crunch_node_operands_member(const unsigned char *node, int opcode_before, const unsigned char *right_before, const unsigned char *negated_before,
                                    const InvDriverCall *calls, int count)
{
  unsigned int left = *(const unsigned int *)(node + 28), right = *(const unsigned int *)(node + 32);
  int rewritten = opcode_before == 72 && parent_rules_for_opcode_73_operands && right_before && right_before[10] == 16, opcode, flags, k = 0;
  opcode = rewritten ? 73 : opcode_before;
  if ( (signed char)node[10] != opcode || opcode < 0 || opcode >= 98 || (rewritten && !negated_before) )
    return 0;
  flags = backend_opcode_class_flags_operands[opcode];
  if ( flags & 0x40 )
  {
    if ( count < 2 || calls[0].kind != INV_DRIVER_CRUNCH || calls[0].a != right || calls[0].b || calls[0].c || calls[0].d || (int)calls[0].e != opcode
         || !calls[0].out || calls[1].kind != INV_DRIVER_CRUNCH_STATE || calls[1].out != left )
      return 0;
    if ( rewritten && ((int)calls[1].a != (signed char)negated_before[10] || calls[1].b != *(const unsigned int *)(negated_before + 28)
                       || calls[1].c != *(const unsigned int *)(negated_before + 32)) )
      return 0;
    left = calls[1].value, k = 2;
  }
  return count == k + 2 && calls[k].kind == INV_DRIVER_CRUNCH && calls[k].a == left && !calls[k].b
         && (int)calls[k].c == (!(flags & 0x20) || (flags & 0x84) ? 16 : 0) && !calls[k].d && (int)calls[k].e == opcode && !calls[k].out
         && calls[k + 1].kind == INV_DRIVER_CRUNCH_STATE;
}
