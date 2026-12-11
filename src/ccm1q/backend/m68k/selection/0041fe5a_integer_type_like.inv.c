/* Inverse of integer_type_like (0041fe5a), from its code: integer_type_of_size of the
   header's backend_type_size_bytes.  So the result gives its signedness and the sizes
   [*low, *high] (inv_integer_type_of_size) the header's size bytes lie in; 0 when it is
   not one of the eight. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_integer_type_like(const void *result, int *signed_requested, int *low, int *high)
{
  return inv_integer_type_of_size(result, signed_requested, low, high);
}
