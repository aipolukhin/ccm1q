/* Inverse of complete_struct_descriptor (004864ef), from its code: struct_descriptor (and
   a "not completely defined" message for size 0: diagnostics, not inverted).  So
   inv_struct_descriptor: the ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_complete_struct_descriptor(InvType *header, const void *result)
{
  return inv_struct_descriptor(header, result);
}
