/* Inverse of add_member_symbol (004348a4), from its code: (C++, opt_50: 004308cc and
   0041ceb1, trap stubs here: not followed, -1; the flag DAT_004a26b0: 004199b0, a trap
   stub: -1) the member found (find_member_record; one: the "member redefined" message,
   not followed), an internal symbol of the name current_function_name and class 98, not
   hashed (ccm_create_internal_symbol), its type (+0x18) the header's 8 bytes
   (copy_words8), its flags (+8) or-ed with the given; the value the symbol.  So the trace
   (the find_member_record and creation calls) and the symbol now are a member when so: the
   flags the creation's (0x40, a name) with the given or-ed in
   (inv_add_member_symbol_member: 1, or 0; -1 unmodelled). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_member_symbol __asm__("DAT_004be690");
extern char stub_flag_member_symbol __asm__("DAT_004a26b0");
extern char function_name_member_symbol[] __asm__("DAT_004be4e0");
int inv_add_member_symbol_member(const unsigned int *record, const unsigned int *type, unsigned int flags, const unsigned int *value,
                                 const InvDriverCall *calls, int count)
{
  if ( opt_50_member_symbol || stub_flag_member_symbol )
    return -1;
  return count == 2 && calls[0].kind == INV_DRIVER_FIND_MEMBER && calls[0].a == (unsigned int)record && calls[1].kind == INV_DRIVER_CREATE_SYMBOL
         && calls[1].b == (unsigned int)function_name_member_symbol && (char)calls[1].c == 98 && calls[1].d == 0 && calls[1].value == (unsigned int)value
         && value[6] == type[0] && value[7] == type[1] && value[2] == (0x40 | flags);
}
