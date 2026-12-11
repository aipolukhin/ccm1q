/* Inverse of find_symbol_of_type (004307e1), from its code: the type copied (copy_words8),
   the internal symbol by the flags (ccm_find_internal_symbol), the value it; C++ (opt_50)
   overloads of function types by 004304c4 and 004305d4 (trap stubs here: -1).  So the
   trace (the one lookup) is a member when its flags are the given and its value the value
   (inv_find_symbol_of_type_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_symbol_of_type __asm__("DAT_004be690");
int inv_find_symbol_of_type_member(unsigned int flags, const unsigned int *value, const InvDriverCall *calls, int count)
{
  if ( opt_50_symbol_of_type )
    return -1;
  return count == 1 && calls[0].kind == INV_DRIVER_FIND_SYMBOL && (unsigned char)calls[0].a == (unsigned char)flags && calls[0].value == (unsigned int)value;
}
