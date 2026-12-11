/* Inverse of parse_parameter_type (00468a51), from its code: parse_declared_type of the
   specifier type, the declared type and the declarator flags with the member storage
   class 89 (a parameter) for the call, the class before restored after; its value the
   value.  So the trace (the one call, the class at its entry), the class before and after
   and the value are a member when the code run on them gives them
   (inv_parse_parameter_type_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_parse_parameter_type_member(unsigned int specifier_type, int declared_type, int declarator_flags, int storage_before, int storage_after, int value,
                                    const InvDriverCall *calls, int count)
{
  return count == 1 && calls[0].kind == INV_DRIVER_PARSE_DECLARED_TYPE && calls[0].a == specifier_type && calls[0].b == (unsigned int)declared_type
         && calls[0].c == (unsigned int)declarator_flags && calls[0].d == 89 && (char)storage_after == (char)storage_before && calls[0].value == (unsigned int)value;
}
