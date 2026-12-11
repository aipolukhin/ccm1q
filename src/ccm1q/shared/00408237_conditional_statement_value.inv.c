/* Inverse of conditional_statement_value (00408237), from its code: a conditional statement
   value (96, 97) split into blocks: its test negated (make_logical_not of +0x1c) branched on
   (bb_ebcc: the jump when false), a new block (bb_beg), its then value (+0x20) added
   (add_statement_expression), the end's jump recorded (ccm1q_record_existing), a new block
   the false jump's target (set_jump_target), its else value (+0x24) added, a new block the
   end jump's target.  So the conditional's words at entry (the wrapper's snapshot), the
   current block before and after and the trace (its callees' records, the current block after
   each) give the conditional (inv_conditional_statement_value_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

static const InvDriverCall *take(const InvDriverCall *calls, int count, int *k, int kind, unsigned int a)
{
  return *k < count && calls[*k].kind == kind && calls[*k].a == a ? &calls[(*k)++] : 0;
}

int inv_conditional_statement_value_member(const InvNode *conditional, unsigned int current_before, unsigned int current_after, const InvDriverCall *calls,
                                           int count)
{
  const InvDriverCall *c;
  unsigned int current = current_before, false_jump, end_jump;
  int k = 0;
  if ( !(c = take(calls, count, &k, INV_DRIVER_LOGICAL_NOT, conditional->left_1c)) || !(c = take(calls, count, &k, INV_DRIVER_BB_EBCC, c->value)) )
    return 0;
  false_jump = c->value, current = c->out;
  if ( !(c = take(calls, count, &k, INV_DRIVER_BB_BEG, current)) )
    return 0;
  current = c->value;
  if ( !(c = take(calls, count, &k, INV_DRIVER_ADD_STMT, conditional->right_20)) )
    return 0;
  current = c->out;
  if ( !(c = take(calls, count, &k, INV_DRIVER_RECORD_EXISTING, current)) )
    return 0;
  end_jump = c->value;
  if ( !(c = take(calls, count, &k, INV_DRIVER_BB_BEG, current)) )
    return 0;
  current = c->value;
  if ( !(c = take(calls, count, &k, INV_DRIVER_JUMP_TARGET, false_jump)) || c->b != current || !(c = take(calls, count, &k, INV_DRIVER_ADD_STMT, conditional->third_24)) )
    return 0;
  current = c->out;
  if ( !(c = take(calls, count, &k, INV_DRIVER_BB_BEG, current)) )
    return 0;
  current = c->value;
  if ( !(c = take(calls, count, &k, INV_DRIVER_JUMP_TARGET, end_jump)) || c->b != current )
    return 0;
  return k == count && current == current_after;
}
