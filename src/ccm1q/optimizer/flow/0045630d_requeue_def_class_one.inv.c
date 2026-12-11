/* Inverse of requeue_def_class_one (0045630d), from its code: along the block's statements
   (+0x18, by +4) each of class 1 (+0x48 byte) queued again (queue_by_def_class: its class
   anew, classes 1 and 2 appended to DAT_004b8698 / DAT_004b86b8); the value 0.  So a
   candidate before (the statements' classes) is a member when the state now reads so: a
   statement of another class kept it, one of class 1 its class by its uses
   (inv_uses_def_class_holds), the queued ones of classes 1 and 2 each list's last ones in
   order (linked by +0x40 and +0x44: append_block_list); the classes before but 1 are the
   ones now, and a class now 2 or 3 was 1 or itself (inv_requeue_def_class_one_member: 1,
   or 0; -1 for a scan not modelled). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int def_list_one_requeue[2] __asm__("DAT_004b8698");
extern unsigned int def_list_two_requeue[2] __asm__("DAT_004b86b8");

/* the queued ones of a list: its last ones in order, linked */
static int list_end(const unsigned int *list, const unsigned int *const *queued, int n)
{
  int k;
  if ( !n )
    return 1;
  if ( (const unsigned int *)list[1] != queued[n - 1] || queued[n - 1][16] )
    return 0;
  for ( k = 1; k < n; ++k )
    if ( (const unsigned int *)queued[k - 1][16] != queued[k] || (const unsigned int *)queued[k][17] != queued[k - 1] )
      return 0;
  return 1;
}

int inv_requeue_def_class_one_member(const unsigned int *block, int value, const unsigned char *classes_before, int count)
{
  static const unsigned int *ones[4096], *twos[4096];
  const unsigned int *statement;
  int k = 0, n1 = 0, n2 = 0, holds;
  if ( value )
    return 0;
  for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1], ++k )
  {
    int c = ((const unsigned char *)statement)[72];
    if ( k >= count || k >= 4096 )
      return -1;
    if ( classes_before[k] != 1 )
    {
      if ( c != classes_before[k] )
        return 0;
      continue;
    }
    if ( c < 1 || c > 3 )
      return 0;
    if ( (holds = inv_uses_def_class_holds(statement, (const unsigned int *)statement[7], c)) != 1 )
      return holds;
    if ( c == 1 )
      ones[n1++] = statement;
    else if ( c == 2 )
      twos[n2++] = statement;
  }
  return k == count && list_end(def_list_one_requeue, ones, n1) && list_end(def_list_two_requeue, twos, n2);
}
