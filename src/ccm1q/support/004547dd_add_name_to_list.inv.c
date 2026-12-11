/* Inverse of add_name_to_list (004547dd), from its code: while the named list is kept
   (name_list_kept) an internal symbol of the name (ccm_create_internal_symbol, class 0) flagged
   8, its +0x20 the old head, becomes the head (name_list_head) and the value; else the value the
   kept byte (0) and the list as it was.  So the head after and the value give the name (the
   symbol's text at +0x30) and the head before (inv_add_name_to_list: 1, or 0 when the head is
   not the value or the symbol is not flagged; the name any (0) when the list is not kept). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_name_to_list(int kept, unsigned int head_after, unsigned int value, InvNameAdded *before)
{
  if ( !kept )
  {
    before->name = 0, before->head = head_after;
    return value == 0;
  }
  if ( !value || head_after != value || !inv_decay_operand_readable((const void *)value, 49) || !(((const unsigned int *)value)[2] & 8) )
    return 0;
  before->name = (const char *)value + 48, before->head = ((const unsigned int *)value)[8];
  return 1;
}
