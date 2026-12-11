/* Inverse of ccm_header_grouping_key (004342a4), from its code: once (the flag
   DAT_004a5d9c) a table (DAT_004b7f40) of the classes 1..31: each the union of the register
   masks of the rules (register_rules) of that class's bit (class 0: 0); the value the
   table's entry of the header's type class (backend_type_class).  So a value gives the
   classes whose entry it is (*classes), the headers of them (backend_type_class's
   inverse); the table before any when the flag was 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int grouping_keys[32] __asm__("DAT_004b7f40");
extern char grouping_built __asm__("DAT_004a5d9c");

int inv_ccm_header_grouping_key(unsigned int value, InvValueSet *classes)
{
  int c;
  classes->count = 0, classes->except = 0;
  if ( !grouping_built )
    return 0;
  for ( c = 0; c < 32; ++c )
    if ( grouping_keys[c] == value && classes->count < INV_VALUES )
      classes->value[classes->count++] = c;
  return classes->count;
}
