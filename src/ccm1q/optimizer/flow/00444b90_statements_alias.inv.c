/* Inverse of statements_alias (00444b90), from its code: the first use of the second
   statement (+0x1c, by word 0) with its byte +0x27, its class (+0x0c) against every use of
   the first with a class (chkalias).  So the value is read by the same tests
   (inv_statements_alias_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl chkalias_statements(int first, int second) __asm__("FUN_00483ea9");

int inv_statements_alias_holds(const unsigned char *first, const unsigned char *second, int value)
{
  const unsigned int *i, *j;
  for ( i = *(const unsigned int *const *)(second + 28); i && !((const unsigned char *)i)[39]; i = (const unsigned int *)i[0] )
    ;
  if ( i )
    for ( j = *(const unsigned int *const *)(first + 28); j; j = (const unsigned int *)j[0] )
      if ( j[3] && chkalias_statements((int)i[3], (int)j[3]) )
        return value == 1;
  return value == 0;
}
