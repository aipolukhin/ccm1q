/* Inverse of flagged_node_callback (00420c9e), from its code: a node with one of
   wanted_node_flags becomes first_flagged_node when the count is 0, and the count goes
   one up; other nodes leave both.  So for a flagged node the count before is one less
   and the first node, when that is 0, this node (the one before any: 2), else as it is
   (1); another node leaves both (1); 0 when the state is not one the call leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *first_flagged_node_inverse __asm__("DAT_004b74d0");
extern int flagged_node_count_inverse __asm__("DAT_004b74d8");
extern unsigned short wanted_node_flags_inverse __asm__("DAT_004b74cc");

int inv_flagged_node_callback(const InvNode *node, int *count_before)
{
  *count_before = flagged_node_count_inverse;
  if ( !(node->flags_08 & wanted_node_flags_inverse) )
    return 1;
  *count_before = flagged_node_count_inverse - 1;
  if ( *count_before < 0 )
    return 0;
  if ( !*count_before )
    return first_flagged_node_inverse == node ? 2 : 0;
  return 1;
}
