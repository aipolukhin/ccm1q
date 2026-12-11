/* Inverse of queue_by_def_class (00455f44), from its code: the record's uses (+0x1c)
   classified (uses_def_class); 1: appended to the list DAT_004b8698 (append_block_list),
   2: to DAT_004b86b8, the value 1; 3 neither; the class kept at +0x48, the value 0 but for
   2.  So the class byte gives the class: its uses read so (inv_uses_def_class_holds), the
   value and the list's end (inv_append_block_list: *tail_before the list's tail before):
   1, 0 not, -1 for a scan not modelled. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int def_list_one_queue[2] __asm__("DAT_004b8698");
extern unsigned int def_list_two_queue[2] __asm__("DAT_004b86b8");

int inv_queue_by_def_class_holds(const unsigned int *record, int value, const unsigned int **tail_before)
{
  int c = ((const unsigned char *)record)[72], holds;
  *tail_before = 0;
  if ( c < 1 || c > 3 )
    return 0;
  if ( (holds = inv_uses_def_class_holds(record, (const unsigned int *)record[7], c)) != 1 )
    return holds;
  if ( value != (c == 2) )
    return 0;
  return c == 3 || inv_append_block_list(c == 1 ? def_list_one_queue : def_list_two_queue, record, tail_before) == 1;
}
