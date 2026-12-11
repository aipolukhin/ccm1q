/* Inverse of is_absolute_path (00490b1b), from its code: a path beginning with / or \\, or
   whose last : is followed by \\ or /.  So the value gives those paths (1) or the rest (0)
   (inv_is_absolute_path_holds reads one). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_is_absolute_path_holds(const char *path, int value)
{
  const char *colon = strrchr(path, ':');
  return (*path == '/' || *path == '\\' || (colon && (colon[1] == '\\' || colon[1] == '/'))) == (value != 0);
}
