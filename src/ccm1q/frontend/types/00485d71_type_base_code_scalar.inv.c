/* Inverse of type_base_code_scalar (00485d71), from its code: the header's
   type_base_code 10, 768 or 512.  So the value gives the headers of those codes (1) or
   the rest (0); inv_type_base_code_scalar_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl type_base_code_scalar(const void *header) __asm__("FUN_0048593d");

int inv_type_base_code_scalar_holds(const void *header, int value)
{
  int code = type_base_code_scalar(header);
  return (code == 10 || code == 768 || code == 512) == (value != 0);
}
