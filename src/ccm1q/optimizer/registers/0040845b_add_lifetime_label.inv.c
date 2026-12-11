/* Inverse of add_lifetime_label (0040845b), from its code: a new action (alloc_action) of
   kind 5 with the payload (+0x18) put in place at the event's handle (get_act_handle,
   ins_action2, no owner flags); then by the home kind: 0 add_home_dead_at, 1
   add_home_reg_at (the value), 2 with a negative value add_home_frame_at (its negation),
   each with the symbol's name (+0x30) at the same handle; the value the label action.  So
   the label gives the payload; for an event (inv_add_lifetime_label_holds: the family by
   membership) the home action is where the backward walk from the handle's slot puts one
   (the walk's few possible places read on the list after), a kind-10 one of the symbol's
   name that ins_action2 placed there: its subtype gives the home kind (5: 0, the
   value any; 1: 1 and the register; 2: 2 and the negated offset); none: the kind any but
   0 and 1 (2 with a value not negative).  The label's own place read without the home
   action (inv_ins_action2_before).  The ways of the home kind (1: 0, 2: 1, 4: 2, 8: none)
   with *value, *home; 0 when the label is not placed for the event. */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct Action { struct Action *next, *previous; unsigned int unknown_08, polymorphic_0c, polymorphic_10; unsigned char flags_14, kind_15, unknown_16[2];
                        unsigned int payload_18; } Action;

static int stops_back(const Action *a)
{
  int k = a->kind_15, c;
  if ( k == 2 || k == 10 || k == 18 || k == 20 || k == 24 || k == 29 || k == 30 )
    return 1;
  if ( k != 5 )
    return 0;
  c = ((const signed char *)(unsigned long)a->payload_18)[20];
  return c == 18 || c == 81;
}

int inv_add_lifetime_label_holds(const unsigned char *label, unsigned int event_index, const unsigned char *symbol, int *value, const unsigned char **home)
{
  const unsigned char *handle = inv_bb_acexp_event_handle(event_index), *owner, *predecessor;
  const Action *at, *boundary, *found = 0;
  const char *name = (const char *)symbol + 48;
  unsigned int argument;
  const char *home_name;
  int ways = 0;
  *value = 0, *home = 0;
  if ( !handle || label[0x15] != 5 || *(const unsigned int *)(label + 0x0c) || *(const unsigned int *)(label + 0x10) || label[0x14] != 4 )
    return 0;
  owner = *(const unsigned char *const *)(handle + 0x0c), predecessor = *(const unsigned char *const *)(handle + 8);
  /* the home action: where the backward walk from the slot puts one, read on the list
     after (the first stop met, the one after it when the slot itself stops, the boundary
     cell's action (it may hold the home now) and the one before, the head): the one that
     is a fresh kind-10 action of the symbol's name placed there by ins_action2 */
  at = *(const Action *const *)(handle + 0x10);
  boundary = predecessor ? **(const Action *const *const *)(predecessor + 0x10) : *(const Action *const *)(owner + 16);
  {
    const Action *start = at, *candidates[6];
    int c, k;
    while ( at && at != boundary && !stops_back(at) )
      at = at->previous;
    candidates[0] = at, candidates[1] = at == start && at ? at->next : 0, candidates[2] = boundary, candidates[3] = boundary ? boundary->previous : 0;
    candidates[4] = *(const Action *const *)(owner + 16), candidates[5] = start ? start->next : 0;
    for ( c = 0; c < 6 && !found; ++c )
    {
      const Action *h = candidates[c];
      for ( k = 0; k < c && h; ++k )
        if ( candidates[k] == h )
          h = 0;
      if ( h && h->kind_15 == 10 && (const unsigned char *)h != label
           && inv_add_home_reg_at_action(owner, handle, (const unsigned char *)h, ((const unsigned char *)h)[0x18], &argument, &home_name) && !strcmp(home_name, name) )
        found = h;
    }
  }
  if ( found )
  {
    int subtype = ((const unsigned char *)found)[0x18];
    if ( inv_ins_action2_before(owner, handle, label, 0, found) )
    {
      *home = (const unsigned char *)found;
      if ( subtype == 5 )
        ways |= 1;
      else if ( subtype == 1 )
        ways |= 2, *value = (int)argument;
      else if ( subtype == 2 )
        ways |= 4, *value = -(int)argument;
    }
  }
  if ( inv_ins_action2(owner, handle, label, 0) )
    ways |= 8;
  return ways;
}
