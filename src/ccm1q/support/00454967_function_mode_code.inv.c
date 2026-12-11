/* Inverse of function_mode_code (00454967), from its code: a #pragma function argument
   compared without case (compare_folded: A-Z as a-z) with "called" gives 2, else with "calling"
   0, else -1.  So the value gives the names: those folding to "called" (2), to "calling" (0),
   or every other (-1) (inv_function_mode_code: 1 with the family, 0 another value); a name is a
   member when it folds so (inv_function_mode_code_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_function_mode_code(int value, InvModeName *family)
{
  if ( value != 2 && value != 0 && value != -1 )
    return 0;
  family->code = value, family->word = value == 2 ? "called" : value == 0 ? "calling" : 0;
  return 1;
}

int inv_function_mode_code_holds(const InvModeName *family, const char *name)
{
  if ( family->word )
    return !strcasecmp(name, family->word);
  return strcasecmp(name, "called") && strcasecmp(name, "calling");
}
