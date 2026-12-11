/* Inverse of type_base_code_is_768 (00485d3e), from its code: the header's
   type_base_code 768.  So the value gives the headers whose code is (1) or is not (0)
   768; inv_type_base_code_is_768_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl type_base_code_768(const void *header) __asm__("FUN_0048593d");

int inv_type_base_code_is_768_holds(const void *header, int value)
{
  return (type_base_code_768(header) == 768) == (value != 0);
}
