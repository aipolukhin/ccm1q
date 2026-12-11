/* Inverse of add_sclife (0045195d), from its code: the event (the statement count: the
   last one, with the end mark 0x40000, kind 0 or the template error) located in the
   variable's records (+0, class-81 records chained by word 0, events +0x2c rising); a
   class-96 variable made 102 with its count (+4) 0 (another class: the template error);
   no record of the event: a new one (allocate_location_symbol) before the first later
   one, its word +4 the value's 28 bits and the kind's 3 at 28, the event, the end mark, a
   given action flag its +0x0c and bit 4 from the event's handle slot (words 4 and 5's bit
   1), the count one more, the value it; a record of the event: by its kind (+4 bits 28) and
   end mark before and the kind given: rewritten (the value it) or kept (the value 0).
   So the value gives, by ways: (1) inserted: the record's kind and 28 bits (the kind any
   with those 3 bits, the value any with those 28), the event (the end mark: the count), the
   flag (s->flag_ways: 1 zero, 2 nonzero), the list before without it, the count before
   one less (s->class_inserted: 1 class 102 then, 2 class 96 with the count any: the count
   now 1); (2) rewritten: the record's word before kind 0 (its 28 bits any), its event (or
   the end's: s->rewritten_end_too), its end mark before set when a kind 0 was given
   (s->kind_zero: that possible), the count kept (s->class_rewritten: 1 class 102, 2 class
   96 with the count now 0); the value 0: a record of the event whose kind is not 0 or that
   has no end mark, the kind 0 given (inv_add_sclife_kept reads an event).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int statement_count_sclife __asm__("DAT_004bd648");

/* (extra: flag bits a caller sets on the record after: add_location_life's 8) */
int inv_add_sclife_masked(const unsigned char *variable, const unsigned int *value, InvSclife *s, unsigned int extra)
{
  const unsigned int *r, *previous = 0;
  unsigned int count = *(const unsigned int *)(variable + 4);
  int ways = 0, mark;
  memset(s, 0, sizeof(*s));
  if ( (signed char)variable[20] != 102 || !value )
    return 0;
  for ( r = *(const unsigned int *const *)variable; r && r != value; previous = r, r = (const unsigned int *)r[0] )
    ;
  if ( !r || ((const unsigned char *)value)[20] != 81 )
    return 0;
  s->kind = (int)(value[1] >> 28 & 7), s->low28 = value[1] & 0xfffffff, s->predecessor = previous, mark = (value[2] & 0x40000) != 0;
  /* (1) inserted: a fresh record (flags 64, the mark and bit 4 the call's), the earlier
     records before its event, the next one later or none; a mark the end's (kind 0, the
     last event) */
  if ( (value[2] & ~(0x40004u | extra)) == 64 && (!previous || (((const unsigned char *)previous)[20] == 81 && previous[11] < value[11]))
       && (!value[0] || ((const unsigned char *)value[0])[20] != 81 || ((const unsigned int *)value[0])[11] > value[11])
       && (!mark || (!s->kind && value[11] + 1 == statement_count_sclife)) )
  {
    const unsigned char *handle = inv_bb_acexp_event_handle(value[11]);
    if ( !value[3] && !(value[2] & 4) )
      s->flag_ways |= 1;
    if ( handle )
    {
      const unsigned int *slot = *(const unsigned int *const *)(handle + 0x10);
      if ( value[3] == slot[4] && ((value[2] >> 2) & 1) == (slot[5] & 1) )
        s->flag_ways |= 2;
    }
    if ( s->flag_ways )
    {
      ways |= 1, s->event_inserted = mark ? statement_count_sclife : value[11];
      s->class_inserted = (count >= 1 ? 1 : 0) | (count == 1 ? 2 : 0);
    }
  }
  /* (2) rewritten: its event, or the end's when marked at the last one; a kind 0 given
     needs the mark before (so now) */
  ways |= 2, s->event_rewritten = value[11], s->rewritten_end_too = mark && !s->kind && value[11] + 1 == statement_count_sclife;
  s->kind_zero = mark && !s->kind, s->class_rewritten = 1 | (count == 0 ? 2 : 0);
  return ways;
}

int inv_add_sclife(const unsigned char *variable, const unsigned int *value, InvSclife *s)
{
  return inv_add_sclife_masked(variable, value, s, 0);
}

/* the value 0: the event's record kept (kind not 0, or no end mark) */
int inv_add_sclife_kept(const unsigned char *variable, unsigned int event_index)
{
  const unsigned int *r;
  int end = event_index == statement_count_sclife;
  if ( end )
    event_index = statement_count_sclife - 1;
  for ( r = *(const unsigned int *const *)variable; r && ((const unsigned char *)r)[20] == 81 && r[11] <= event_index; r = (const unsigned int *)r[0] )
    if ( r[11] == event_index )
      return (r[1] >> 28 & 7) != 0 || !(r[2] & 0x40000);
  return 0;
}
