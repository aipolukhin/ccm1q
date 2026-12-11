/* Inverse of next_path_element (004954e2), from its code: the element the cursor's text, its
   length to the first ; (the cursor then after it, the value the cursor) or to the end (the
   cursor none, the value the cursor's slot).  So the cursor before is the element; the
   state now gives which (inv_next_path_element_holds: 1 when the element, length, cursor
   and value are such, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_next_path_element_holds(char *const *cursor, const char *element, unsigned int length, const void *value)
{
  const char *separator = strchr(element, ';');
  if ( separator )
    return length == (unsigned int)(separator - element) && *cursor == separator + 1 && value == separator + 1;
  return length == (unsigned int)strlen(element) && !*cursor && value == cursor;
}
