/* Inverse of reset_counter_once (00468dc0), from its code: with an argument, or the first
   time (the flag DAT_004b8bdc 0), the counter (DAT_004b8be0) 0 and the flag 1; the value
   the counter.  So the value gives, by ways: (1) reset (the argument nonzero, or the flag
   before 0; the counter before any): the value 0; (2) kept (the argument 0, the flag
   before 1): the counter the value.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int counter_once __asm__("DAT_004b8be0");
extern char flag_once __asm__("DAT_004b8bdc");

int inv_reset_counter_once(int value)
{
  if ( !flag_once || counter_once != value )
    return 0;
  return (value == 0 ? 1 : 0) | 2;
}
