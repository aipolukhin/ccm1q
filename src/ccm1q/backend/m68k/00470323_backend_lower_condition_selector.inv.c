/* Inverse of backend_lower_condition_selector (00470323), from its code: with
   float_rules_flag and a float class (8, 9) the conditions 'V'..'[' give 13, 14, 19, 15,
   21, 17; else 'V' 1, 'W' 2, and 'X', 'Y', 'Z', '[' give 7, 9, 10, 8 for the classes of
   mask 0x300CA8, else 3, 5, 6, 4; *auxiliary_output 0; other conditions go to the
   failure message (outside).  So a result gives its condition and its classes (bits). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char float_rules_flag_condition __asm__("DAT_004ac044");

int inv_backend_lower_condition_selector(int result, int *condition_code, unsigned int *classes)
{
  static const int floats[6] = {13, 14, 19, 15, 21, 17}, plain[6][2] = {{1, 1}, {2, 2}, {3, 7}, {5, 9}, {6, 10}, {4, 8}};
  unsigned int float_classes = float_rules_flag_condition ? 0x300u : 0, other = ~float_classes;
  int k;
  for ( k = 0; k < 6; ++k )
  {
    if ( float_classes && result == floats[k] )
      return *condition_code = 'V' + k, *classes = float_classes, 1;
    if ( result == plain[k][0] && result == plain[k][1] )
      return *condition_code = 'V' + k, *classes = other, 1;
    if ( result == plain[k][1] )
      return *condition_code = 'V' + k, *classes = other & 0x300CA8u, 1;
    if ( result == plain[k][0] )
      return *condition_code = 'V' + k, *classes = other & ~0x300CA8u, 1;
  }
  return 0;
}
