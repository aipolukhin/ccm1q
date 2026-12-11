/* Inverse of find_rewrite_use (00461805), from its code: the handle's rewrite uses (+0x1c,
   chained by word 0) walked to the first one without +0x0c of the owner identity (+0x10);
   none and the create flag: a new one (new_rewrite_use) with the identity, the handle
   (+4), pushed on the list; the value the use (0 for none).  So the value gives, by ways:
   (1) found: the use on the list, no earlier one of the identity, the flag any; (2) made:
   the use the list's head with the identity and the handle, none of the identity after
   it, the list before its next, the flag nonzero, its other fields new_rewrite_use's
   (cleared; *record_ways: 1 popped from the free list DAT_004b8794, its word 0 lost, 2
   allocated with the free list empty); (4) the value 0: none of the identity, the flag 0.
   The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free_find __asm__("DAT_004b8794");

/* a made use's record: new_rewrite_use's fields but the identity cleared; its ways */
static int made(const unsigned int *use)
{
  const unsigned char *bytes = (const unsigned char *)use;
  int k;
  if ( use[3] || use[5] || use[6] || use[7] )
    return 0;
  for ( k = 0x20; k < 0x28; ++k )
    if ( bytes[k] )
      return 0;
  return 1 | (rewrite_use_free_find ? 0 : 2);
}

static int first_of(const unsigned int *use, const void *identity, const unsigned int *stop)
{
  for ( ; use && use != stop; use = (const unsigned int *)use[0] )
    if ( !use[3] && (const void *)use[4] == identity )
      return 1;
  return 0;
}

int inv_find_rewrite_use(const unsigned char *handle, const void *identity, const unsigned int *value, int *record_ways)
{
  const unsigned int *head = *(const unsigned int *const *)(handle + 0x1c);
  int ways = 0;
  *record_ways = 0;
  if ( !value )
    return first_of(head, identity, 0) ? 0 : 4;
  if ( value[3] || (const void *)value[4] != identity )
    return 0;
  if ( !first_of(head, identity, value) )
  {
    const unsigned int *at;
    for ( at = head; at && at != value; at = (const unsigned int *)at[0] )
      ;
    if ( at == value )
      ways |= 1;
  }
  if ( head == value && (const unsigned char *)value[1] == handle && !first_of((const unsigned int *)value[0], identity, 0)
       && (*record_ways = made(value)) )
    ways |= 2;
  return ways;
}
