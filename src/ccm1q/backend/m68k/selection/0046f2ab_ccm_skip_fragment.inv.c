/* Inverse of ccm_skip_fragment (0046f2ab), from its code: from the start, on to the first
   "$c" (just past it) or, with c 0, the first '$'; the end when none.  So for a text
   (from base) and a result: the starts are those after the last match before it (memrchr
   for the '$'s) up to the match itself, or up to the end when the result is the end:
   [*earliest, *latest]. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_skip_fragment(const char *base, const char *result, int wanted, const char **earliest, const char **latest)
{
  const char *p, *limit;
  if ( result < base )
    return 0;
  if ( wanted && *result )
  {
    /* past a match: "$c" just before the result, the first from the start */
    if ( result - base < 2 || result[-2] != '$' || result[-1] != wanted )
      return 0;
    *latest = limit = result - 2;
  }
  else if ( !*result )
  {
    /* the end: no match from the start (or one just before the end, which ends there too) */
    *latest = limit = result;
    if ( wanted && result - base >= 2 && result[-2] == '$' && result[-1] == wanted )
      limit = result - 2;
  }
  else
  {
    if ( wanted || *result != '$' )
      return 0;
    *latest = limit = result;   /* (c 0: the first '$') */
  }
  /* the starts after the last match before the limit */
  *earliest = base;
  for ( p = limit; p > base && (p = memrchr(base, '$', (unsigned int)(p - base))); )
    if ( !wanted || p[1] == wanted )
    {
      *earliest = p + 1;
      break;
    }
  return 1;
}
