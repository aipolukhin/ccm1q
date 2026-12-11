/* Inverse of ins_action2 (0040887c), from its code: an action of kind 2 goes before the
   first action from the handle's predecessor's boundary (or the owner's list) on of the
   kinds that stop it (1, 3, 4, 10..21, 23, 25..27, 29; kind 5 by its payload's class: 18
   past a guard, outside 16..79), skipping 2, 6..9, 24, 30; another kind before the action
   reached walking back from the handle's boundary (kinds 2, 10, 18, 20, 24, 29, 30 and 5
   of class 18/81 stop it: the one after; the predecessor's boundary or the owner's list
   reached: there).  Its links set, its previous's next it and flag 2 cleared (or the list
   head it), the owner's flags ORed.  So the list after with the action in it gives: the
   action out (its links before any, its previous's flag 2 before any), the owner's flags
   before with the given bits any; 1 when the walk on the list without it stops at the
   action's next, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct Action { struct Action *next, *previous; unsigned int unknown_08, polymorphic_0c, polymorphic_10; unsigned char flags_14, kind_15, unknown_16[2];
                        unsigned int payload_18; } Action;

static const Action *skip_forward(const Action *a, const Action *action, const Action *absent)
{
  while ( a && (a == action || a == absent) )
    a = a->next;
  return a;
}

static int payload_class(const Action *a)
{
  return ((const signed char *)(unsigned long)a->payload_18)[20];
}

/* the walk on the lists without the action and without one inserted after it (absent:
   0 none) */
static int placed(const unsigned char *owner, const unsigned char *handle, const Action *action, unsigned int owner_flags, const Action *absent)
{
  const Action *list_head = *(const Action *const *)(owner + 16), *at, *stop;
  const unsigned char *predecessor = *(const unsigned char *const *)(handle + 8);
  const Action *previous = action->previous;
  while ( previous && previous == absent )
    previous = previous->previous;   /* (the one before without the absent one) */
  if ( (*(const unsigned int *)(owner + 4) & owner_flags) != owner_flags || !action->next || action->next->previous != action )
    return 0;
  if ( previous ? skip_forward(previous->next, 0, absent) != action || (previous->flags_14 & 2) : skip_forward(list_head, 0, absent) != action )
    return 0;
#define SKIP(a) skip_forward(a, action, absent)   /* (the lists without the action, and the absent one) */
  if ( action->kind_15 == 2 )
  {
    const unsigned char *guard_owner = predecessor ? predecessor : handle;
    at = predecessor ? **(const Action *const *const *)(predecessor + 16) : list_head;
    for ( ;; )
    {
      int k;
      at = SKIP(at);
      if ( !at )
        return 0;
      k = at->kind_15;
      if ( k == 1 || k == 3 || k == 4 || (k >= 10 && k <= 21) || k == 23 || (k >= 25 && k <= 27) || k == 29 )
        break;
      if ( k == 2 || (k >= 6 && k <= 9) || k == 24 || k == 30 )
      {
        at = at->next;
        continue;
      }
      if ( k == 5 )
      {
        int c = payload_class(at);
        if ( c == 18 ? !*(const unsigned int *)(guard_owner + 24) : c < 16 || c > 79 )
          break;
        at = at->next;
        continue;
      }
      return 0;   /* (the template error) */
    }
    return at == action->next;
  }
  at = *(const Action *const *)(handle + 16);
  stop = SKIP(predecessor ? **(const Action *const *const *)(predecessor + 16) : list_head);   /* (the boundary before: a cell now the action's held its next) */
  for ( ;; )
  {
    int k;
    while ( at && (at == action || at == absent) )
      at = at->previous;   /* (walking back past the action: it was not there) */
    if ( at == stop )
      break;
    if ( !at )
    {
      at = SKIP(list_head);
      break;
    }
    k = at->kind_15;
    if ( k == 2 || k == 10 || k == 18 || k == 20 || k == 24 || k == 29 || k == 30 || (k == 5 && (payload_class(at) == 18 || payload_class(at) == 81)) )
    {
      at = SKIP(at->next);
      break;
    }
    if ( k == 1 || k == 3 || k == 4 || (k >= 6 && k <= 9) || (k >= 11 && k <= 17) || k == 19 || k == 21 || k == 23 || (k >= 25 && k <= 28) || k == 5 )
    {
      at = at->previous;
      continue;
    }
    return 0;
  }
#undef SKIP
  return at == skip_forward(action->next, action, absent);
}

int inv_ins_action2(const unsigned char *owner, const unsigned char *handle, const void *action, unsigned int owner_flags)
{
  return placed(owner, handle, action, owner_flags, 0);
}

int inv_ins_action2_before(const unsigned char *owner, const unsigned char *handle, const void *action, unsigned int owner_flags, const void *absent)
{
  return placed(owner, handle, action, owner_flags, absent);
}
