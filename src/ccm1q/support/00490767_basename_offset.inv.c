/* Inverse of basename_offset (00490767), from its code: path_basename of the path less the
   path.  So the trace is the one path_basename of it and the value its offset
   (inv_basename_offset_member: 1, or 0); the base name is path_basename's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_basename_offset_member(const char *path, int value, const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_BASENAME && calls[0].a == (unsigned int)path && calls[0].value == (unsigned int)(path + value);
}
