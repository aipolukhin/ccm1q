/* Inverse of note_subexpression (0047612e), from its code: the expression's identity
   (ccm_expression_identity); along the objects (DAT_004b9908, by +0) the first unflagged
   one (+0x21) of the identity (+0x10) and weight (+0x0c) whose first occurrence's (+0x14)
   expression (+0x10) is the same (ccm_same_expression); none: a new 36-byte object (its
   flags +0x20/+0x21 0, count +8 0, the identity, the weight, no occurrences) put before
   the first object of a lower weight (signed; the list linked both ways by +0/+4, the
   tail DAT_004b990c) with its orefs (add_orefs of it and the expression).  Then a new
   occurrence cell (20 bytes: +0 none, +4 the object's last before, +8 the object, +0x0c
   DAT_004b9900, +0x10 the expression) appended (the object's last +0x18 it, its count one
   more, the first +0x14 it when the count is 1, else linked after the last), the
   expression's +0x18 it, the value it.  So the trace (the identity, the comparisons with
   their values, the add_orefs of a new object) and the state now are a member when the
   find replayed on the list (without the new object) gives the comparisons and the object
   and cell are so (inv_note_subexpression_member: 1, or 0); the calls' effects are their
   inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *object_list_note __asm__("DAT_004b9908");
extern const unsigned int *object_tail_note __asm__("DAT_004b990c");
extern unsigned int occurrence_mark_note __asm__("DAT_004b9900");
int inv_note_subexpression_member(const unsigned int *expression, int weight, const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *object = (const unsigned int *)value[2], *i, *found = 0, *previous;
  unsigned int identity;
  int at = 1, created;
  if ( count < 1 || calls[0].kind != INV_DRIVER_IDENTITY || calls[0].a != (unsigned int)expression )
    return 0;
  identity = calls[0].value;
  created = count >= 2 && calls[count - 1].kind == INV_DRIVER_ADD_OREFS && calls[count - 1].a == (unsigned int)object && calls[count - 1].b == (unsigned int)expression
            && calls[count - 2].kind == INV_DRIVER_ALLOCATE36;   /* (the new object's allocation record, batch 133) */
  for ( i = object_list_note; i && !found; i = (const unsigned int *)i[0] )
  {
    if ( created && i == object )
      continue;
    if ( ((const unsigned char *)i)[33] || i[4] != identity || (int)i[3] != weight )
      continue;
    if ( at >= count || calls[at].kind != INV_DRIVER_SAME_EXPRESSION || calls[at].a != (unsigned int)expression
         || calls[at].b != ((const unsigned int *)i[5])[4] )
      return 0;
    if ( calls[at++].value )
      found = i;
  }
  if ( at + 2 * created != count || (created ? found != 0 : found != object) )
    return 0;
  if ( created )
  {
    const unsigned int *after = (const unsigned int *)object[0];
    if ( ((const unsigned char *)object)[32] || ((const unsigned char *)object)[33] || object[4] != identity || (int)object[3] != weight || object[2] != 1
         || (const unsigned int *)object[5] != value )
      return 0;
    for ( i = object_list_note; i && i != object; i = (const unsigned int *)i[0] )
      if ( (int)i[3] < weight )
        return 0;
    if ( !i || (after && (int)after[3] >= weight) || (after ? (const unsigned int *)after[1] != object : object_tail_note != object) )
      return 0;
    previous = (const unsigned int *)object[1];
    if ( previous ? (const unsigned int *)previous[0] != object : object_list_note != object )
      return 0;
  }
  /* the occurrence cell, appended */
  if ( value[0] || value[3] != occurrence_mark_note || value[4] != (unsigned int)expression || (const unsigned int *)object[6] != value || expression[6] != (unsigned int)value )
    return 0;
  if ( (object[2] == 1) != !value[1] )
    return 0;
  return object[2] == 1 ? (const unsigned int *)object[5] == value : ((const unsigned int *)value[1])[0] == (unsigned int)value;
}
