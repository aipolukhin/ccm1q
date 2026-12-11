/* Inverse of add_or_note_expression (0042bf31), from its code: with home_frames_off the tree is
   noted (note_single_expression into single_expression_record, a trap stub in the Linux build:
   refused -1) unless statements were seen (statement_kinds_seen: nothing); else added to the
   current block (add_statement_expression).  So the trace gives the tree
   (inv_add_or_note_expression_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int home_frames_off_note __asm__("DAT_004be754");
extern int statement_kinds_seen_note __asm__("DAT_004be7e0");

int inv_add_or_note_expression_member(const void *tree, const InvDriverCall *calls, int count)
{
  if ( home_frames_off_note )
    return statement_kinds_seen_note ? count == 0 : -1;
  return count == 1 && calls[0].kind == INV_DRIVER_ADD_STMT && calls[0].a == (unsigned int)tree;
}
