/* Inverse of paths_differ (00495610), from its code: the first path's characters against the
   second's in order; a mismatch passes when fold_path_case is set and the two fold to one
   letter (ascii_lower), or when one is '/' and the other '\\'; any other mismatch gives 1; at
   the first path's end the value is whether the second goes on.  So the value is the pair's
   relation (inv_paths_differ_holds: 1 when the value is the pair's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char fold_path_case_differ __asm__("DAT_004b5ea0");
static int folded(int c)
{
  return c >= 'A' && c <= 'Z' ? c + 32 : c;
}
int inv_paths_differ_holds(const char *first_path, const char *second_path, int value)
{
  int differ = 0;
  for ( ; *first_path; ++first_path, ++second_path )
    if ( *first_path != *second_path && !(fold_path_case_differ && folded((signed char)*first_path) == folded((signed char)*second_path))
         && !((*first_path == '/' && *second_path == '\\') || (*second_path == '/' && *first_path == '\\')) )
    {
      differ = 1;
      break;
    }
  if ( !differ )
    differ = *second_path != 0;
  return (value != 0) == differ;
}
