/* Inverse of declaration_statement (004358e3), from its code: external_declarations for a
   declaration inside a block (not in a linkage block) with the scope kind and the
   initializer flags, its default storage the dialect's flag (opt_50 set) for kind 1, else
   the current storage class; its value the value.  So the trace (the one call), the
   dialect and storage class at entry and the value are a member when the code run on them
   gives them (inv_declaration_statement_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_declaration_statement_member(int scope_kind, int initializer_flags, int dialect, int storage_class, int value, const InvDriverCall *calls, int count)
{
  unsigned int storage = scope_kind == 1 ? (unsigned int)((char)dialect != 0) : (unsigned int)(unsigned char)storage_class;
  return count == 1 && calls[0].kind == INV_DRIVER_EXTERNAL_DECLARATIONS && calls[0].a == (unsigned int)scope_kind && calls[0].b == storage && !calls[0].c
         && calls[0].d == (unsigned int)initializer_flags && calls[0].value == (unsigned int)value;
}
