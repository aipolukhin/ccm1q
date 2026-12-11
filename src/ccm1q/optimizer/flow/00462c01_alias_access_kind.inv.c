/* Inverse of alias_access_kind (00462c01), from its code: a symbol with the bits 3 at +9:
   the type class's code (2/3: 0, 4/5: 1, 6/7: 2, 8: 3, 9: 4, 10/20: 5, 11/21: 6, else 1) with
   8 for the bit 1; else 17 for the classes 20, 21 and 16 for the rest.  So a value gives the
   symbol's bits (8: bit 1; below 16 some bit; 16/17 none) and the classes (*classes: the
   code's, 20..21 for 17, the rest for 16). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_alias_access_kind(int value, int *symbol_bits, InvValueSet *classes)
{
  static const int codes[22] = {1, 1, 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 1, 1, 1, 1, 1, 1, 1, 1, 5, 6};
  int c;
  classes->count = 0, classes->except = 0;
  if ( value == 16 || value == 17 )
  {
    *symbol_bits = 0, classes->value[classes->count++] = 20, classes->value[classes->count++] = 21, classes->except = value == 16;
    return;
  }
  *symbol_bits = value & 8 ? 1 : 2;   /* (bit 1 set; else bit 2 only) */
  for ( c = 0; c < 22; ++c )
    if ( codes[c] == (value & 7) )
      classes->value[classes->count++] = c;
  if ( (value & 7) == 1 )
    classes->except = 1, classes->count = 0;   /* (1: every class but those of another code) */
  if ( classes->except )
    for ( c = 0; c < 22; ++c )
      if ( codes[c] != 1 )
        classes->value[classes->count++] = c;
}
