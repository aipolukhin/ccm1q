/* Inverse of float_classes_allowed (00471255), from its code: 1 when float_rules_flag
   (DAT_004ac044) is set or neither class (the second and third arguments) is 8 or 9; the
   first argument unused.  So the value gives the arguments' family: 1 the flag set and
   any classes, or both classes outside {8, 9}; 0 the flag clear and a class 8 or 9; the
   first argument any (inv_float_classes_allowed_holds: 1 when the arguments are of the
   value's family, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char float_rules_flag_allowed __asm__("DAT_004ac044");
int inv_float_classes_allowed_holds(int second, int third, int value)
{
  int fp = second == 8 || second == 9 || third == 8 || third == 9;
  return value == (float_rules_flag_allowed || !fp);
}
