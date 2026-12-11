/* Inverse of find_label_record (0041481f), from its code: the first record of label_list
   (linked by word 0) whose text (+4) equals the name; none found: a new 16-byte record (the
   pool's) with the list as its next, a copy of the name (allocate_action_bytes, strcpy) at
   +4, byte +8 2 and +12 0, the list it; the value the record.  So the value is the first
   record of the list with that text, and the list before is the list now (found) or, for a
   record at the head made so (byte 2, +12 0, no later record with the text), its next
   (made) (inv_find_label_record: 1 with the preimages of the list before in
   lists[0..*count), 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *label_list_find __asm__("DAT_004be7e8");
int inv_find_label_record(const char *name, const unsigned int *value, const unsigned int **lists, int *count)
{
  const unsigned int *r;
  *count = 0;
  for ( r = label_list_find; r && r != value; r = (const unsigned int *)r[0] )
    if ( !strcmp((const char *)r[1], name) )
      return 0;   /* (an earlier record has the text: it would be the value) */
  if ( !r || strcmp((const char *)value[1], name) )
    return 0;
  lists[(*count)++] = label_list_find;
  if ( value == label_list_find && ((const unsigned char *)value)[8] == 2 && !value[3] )
  {
    for ( r = (const unsigned int *)value[0]; r && strcmp((const char *)r[1], name); r = (const unsigned int *)r[0] )
      ;
    if ( !r )
      lists[(*count)++] = (const unsigned int *)value[0];
  }
  return 1;
}
