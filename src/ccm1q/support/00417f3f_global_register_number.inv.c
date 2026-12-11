/* Inverse of global_register_number (00417f3f), from its code: the reserved_register_specs
   slots in order while their register is not negative, the first whose name (-r
   register=name) is set and equal to the name (strcmp): its register; none: -1 (all of eax:
   the owned IDB's types-v8 int; the caller tests the whole word).  So a register value comes
   from a name equal to that slot's name with no earlier slot's name equal, -1 from a name no
   slot has
   (inv_global_register_number_holds: 1 when the value is the name's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int reserved_register_specs_global[32] __asm__("DAT_004a26d8");
int inv_global_register_number_holds(const char *name, int value)
{
  int k;
  for ( k = 0; k < 16 && reserved_register_specs_global[2 * k] >= 0; ++k )
    if ( reserved_register_specs_global[2 * k + 1] && !strcmp((const char *)reserved_register_specs_global[2 * k + 1], name) )
      return value == reserved_register_specs_global[2 * k];
  return value == -1;
}
