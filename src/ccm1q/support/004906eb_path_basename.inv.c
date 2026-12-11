/* Inverse of path_basename (004906eb), from its code: the path after its last /, then after
   the last \\ in that, then after the last : in that.  So the value is that suffix of the
   path (inv_path_basename_holds: 1 when it is, 0 not); the paths giving a name are those
   ending in it after such a separator, or the name itself. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_path_basename_holds(const char *path, const char *value)
{
  const char *at;
  if ( (at = strrchr(path, '/')) )
    path = at + 1;
  if ( (at = strrchr(path, '\\')) )
    path = at + 1;
  if ( (at = strrchr(path, ':')) )
    path = at + 1;
  return value == path;
}
