/* Inverse of add_alias_class_use (00462709), from its code: the context's first use (+0x1c,
   by word 0) with a class (+0x0c) gets the class merged (alias_class_merge with the given
   first); none: a new use (new_rewrite_use) with no identity, the class, the context,
   pushed.  So the value gives, by ways: (1) merged: no use before it has a class, its
   class before among inv_alias_class_merge's (*classes); (2) made: the use the list's head
   with the given class, no identity, the context, none after it with a class.  The
   ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_alias_class_use(const unsigned char *context, unsigned int alias_class, const unsigned int *value, InvValueSet *classes)
{
  const unsigned int *at, *head = *(const unsigned int *const *)(context + 0x1c);
  int ways = 0;
  classes->count = 0, classes->except = 0;
  for ( at = head; at && at != value; at = (const unsigned int *)at[0] )
    if ( at[3] )
      return 0;
  if ( at == value )
  {
    inv_alias_class_merge((int)alias_class, (int)value[3], classes);
    if ( classes->count || classes->except )
      ways |= 1;
  }
  if ( head == value && value[3] == alias_class && !value[4] && (const unsigned char *)value[1] == context )
  {
    for ( at = (const unsigned int *)value[0]; at && !at[3]; at = (const unsigned int *)at[0] )
      ;
    if ( !at )
      ways |= 2;
  }
  return ways;
}
