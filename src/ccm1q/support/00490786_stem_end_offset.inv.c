/* Inverse of stem_end_offset (00490786), from its code: the base name (path_basename), its
   last . (strrchr) or its end (strchr of 0), the offset of that from the path.  So the
   trace is the one path_basename of the path, and the value the offset of the last . of
   its base name or of its end (inv_stem_end_offset_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_stem_end_offset_member(const char *path, int value, const InvDriverCall *calls, int count)
{
  const char *base, *dot;
  if ( count != 1 || calls[0].kind != INV_DRIVER_BASENAME || calls[0].a != (unsigned int)path )
    return 0;
  base = (const char *)calls[0].value;
  dot = strrchr(base, '.');
  return value == (dot ? dot : base + strlen(base)) - path;
}
