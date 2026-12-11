/* 00418bd2 line_comments_allowed (READ: true without opt_18 or with opt_50_dialect (the scanner takes // comments then)) */
#include "ccm1q_raw.h"
extern char opt_18 __asm__("DAT_004be658");
extern char opt_50_dialect __asm__("DAT_004be690");
BOOL line_comments_allowed() __asm__("FUN_00418bd2");

BOOL line_comments_allowed()
{
  return !opt_18 || opt_50_dialect;
}
