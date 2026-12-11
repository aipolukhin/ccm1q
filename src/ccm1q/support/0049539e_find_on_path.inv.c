/* Inverse of find_on_path (0049539e), from its code: an absolute name (is_absolute_path) is
   copied out when accessible (file_accessible of it, the mode) and shorter than the size,
   else the out empty; the value 0.  A relative one is tried in each element of the path list
   (next_path_element: up to its ';'): the element and '/' (when it has characters and they
   fit) and the name (when it fits), the first accessible one kept and the value the cursor
   after its element; none: the out empty, the value the cursor (none).  So the trace (the
   file_accessible records, the one fact the OS gives) and the list read by
   next_path_element's rule give the out and the value (the absolute test's record first) (inv_find_on_path_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_find_on_path_member(int mode, const char *name, const char *paths, const char *out, int size, int value, const InvDriverCall *calls, int count)
{
  static char candidate[2048];
  const char *cursor = paths, *element, *separator;
  int length = (int)strlen(name), k = 1, n;
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_ABSOLUTE || calls[0].a != (unsigned int)name )   /* (the test's record, batch 128) */
    return 0;
  if ( calls[0].value )
  {
    if ( count != 2 || calls[1].kind != INV_DRIVER_FILE_ACCESS || calls[1].a != (unsigned int)name || (int)calls[1].b != mode || value )
      return 0;
    return calls[1].value && length < size ? !strcmp(out, name) : !out[0];
  }
  while ( cursor )
  {
    element = cursor, separator = strchr(cursor, ';');
    n = separator ? (int)(separator - cursor) : (int)strlen(cursor), cursor = separator ? separator + 1 : 0;
    candidate[0] = 0;
    if ( n && n + 1 < size && n + 2 < (int)sizeof(candidate) )
      memcpy(candidate, element, (unsigned int)n), strcpy(candidate + n, "/");
    if ( (int)strlen(candidate) + length < size && (int)strlen(candidate) + length < (int)sizeof(candidate) )
    {
      strcat(candidate, name);
      if ( k >= count || calls[k].kind != INV_DRIVER_FILE_ACCESS || calls[k].a != (unsigned int)out || (int)calls[k].b != mode )
        return 0;
      if ( calls[k++].value )
        return k == count && !strcmp(out, candidate) && value == (int)cursor;
    }
  }
  return k == count && !out[0] && value == 0;
}
