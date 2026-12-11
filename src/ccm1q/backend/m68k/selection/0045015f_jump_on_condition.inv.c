/* Inverse of jump_on_condition (0045015f), from its code: the label pair (the jump label, 0)
   on the stack, every temporary spilled (ccm_spill_all_temporaries), the condition node
   tested (test_condition with the pair), clear_and_jump of its condition to the label with
   the annotation, and a second label the test made put (put_internal_label_line).  So the
   trace (the spill's and the test's pre-order records, the jump's, the label's) gives the
   node, the label and the annotation (inv_jump_on_condition_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_jump_on_condition_member(unsigned int condition_node, unsigned int jump_label, unsigned int annotation, const InvDriverCall *calls, int count)
{
  unsigned int second_label;
  if ( count < 3 || calls[0].kind != INV_DRIVER_SPILL_ALL || calls[1].kind != INV_DRIVER_TEST_CONDITION || calls[1].a != condition_node
       || calls[1].c != jump_label || calls[1].d || calls[2].kind != INV_DRIVER_CLEAR_JUMP || calls[2].a != calls[1].value || calls[2].b != jump_label
       || calls[2].c != annotation )
    return 0;
  second_label = calls[1].out;
  if ( !second_label )
    return count == 3;
  return count == 4 && calls[3].kind == INV_DRIVER_LABEL_LINE && calls[3].a == second_label;
}
