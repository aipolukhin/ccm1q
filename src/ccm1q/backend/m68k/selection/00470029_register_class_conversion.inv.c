/* Inverse of register_class_conversion (00470029), from its code.  For a first class its
   tests split the second classes into the floats {8, 9}, the switch groups {2, 3},
   {4, 5, 10, 20}, {6, 7, 11, 21} and the rest: with a float on either side the value is
   (float_rules_flag) 1 unless both are floats, (else) 1 unless they are the same; else
   group 1: 1 for a first class 13..18; group 2: also -1 for first 3; group 3: also -1 for
   first 3, 5, 10, 20; the rest 0.  So the second classes giving a value are the listed
   ones whose result it is, or (when the rest's is) every class but those whose result is
   not. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char float_rules_flag_conversion __asm__("DAT_004ac044");

static int result_of(int first, int second, int listed)
{
  int first_float = first == 8 || first == 9, second_float = second == 8 || second == 9, wide = first >= 13 && first <= 18;
  if ( first_float || second_float )
    return float_rules_flag_conversion ? !first_float || !second_float : second != first;
  if ( !listed )
    return 0;
  if ( second == 2 || second == 3 )
    return wide;
  if ( second == 4 || second == 5 || second == 10 || second == 20 )
    return wide ? 1 : first == 3 ? -1 : 0;
  return wide ? 1 : first == 3 || first == 5 || first == 10 || first == 20 ? -1 : 0;
}

void inv_register_class_conversion(int first, int value, InvValueSet *seconds)
{
  static const int listed[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 20, 21};
  int k, rest = first == 8 || first == 9 ? 1 : 0;   /* (a float first: every other second gives 1) */
  seconds->except = rest == value, seconds->count = 0;
  for ( k = 0; k < 12; ++k )
    if ( (result_of(first, listed[k], 1) == value) != seconds->except )
      seconds->value[seconds->count++] = listed[k];
}
