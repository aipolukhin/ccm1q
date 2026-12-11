/* 00420c9e flagged_node_callback (READ: a node with the flag bits: the first kept, the count one more) */
#include "ccm1q_raw.h"
extern int first_flagged_node __asm__("DAT_004b74d0");
extern int flagged_node_count __asm__("DAT_004b74d8");
extern __int16 wanted_node_flags __asm__("DAT_004b74cc");
void __cdecl flagged_node_callback(SdsNodeCandidate *node) __asm__("FUN_00420c9e");

void __cdecl flagged_node_callback(SdsNodeCandidate *node)
{
  if ( (node->flags_candidate & (unsigned __int16)wanted_node_flags) != 0 )
  {
    if ( !flagged_node_count )
      first_flagged_node = (int)node;
    ++flagged_node_count;
  }
}
