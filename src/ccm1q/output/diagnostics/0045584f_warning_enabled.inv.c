/* Inverse of warning_enabled (0045584f), from its code: 1 when forced (the first argument
   not 0) or the message's warning class is enabled.  So for a message: an enabled one gives
   1 for every first argument; another gives 1 for the nonzero ones and 0 for 0 (a value
   set of the first argument). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_warning_enabled(const unsigned char *message, int value, InvValueSet *forced)
{
  int enabled = inv_warning_class_enabled_first_byte(inv_warning_class_enabled(), 1, message[0]);
  forced->count = 0;
  if ( enabled )
  {
    forced->except = value != 0;   /* (all, or none) */
    return;
  }
  forced->value[forced->count++] = 0;
  forced->except = value != 0;
}
