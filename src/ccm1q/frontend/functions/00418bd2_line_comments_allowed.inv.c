/* Inverse of line_comments_allowed (00418bd2), from its code: 1 without opt_18
   (DAT_004be658) or with opt_50_dialect (DAT_004be690), else 0.  So the value is read by
   the same rule: 1 when it is the call's, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_18_comments __asm__("DAT_004be658");
extern char opt_50_dialect_comments __asm__("DAT_004be690");
int inv_line_comments_allowed_holds(int value)
{
  return value == (!opt_18_comments || opt_50_dialect_comments);
}
