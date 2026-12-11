/* Inverse of ccm_source_lookup (004045d8), from its code: 1 for a variable without flag
   0x400, whose type passes no ccm_qualifier_test(0x80, 2), without flag 0x1000 when the
   function has inline asm, forced or with opt_24 or flags 0x400800, and (when asked) a free
   register of its class (class_register_free not -1).  So the variables giving a value are
   those whose features meet that conjunction (1) or not (0); inv_ccm_source_lookup_holds
   reads them. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_24_lookup __asm__("DAT_004be664");
extern char has_inline_asm_lookup __asm__("DAT_004be87c");
extern int __cdecl qualifier_test_lookup(void *header, unsigned int qualifier_mask, unsigned int kind_mask) __asm__("FUN_00485dc3");
extern int __cdecl class_register_free_lookup(void *header) __asm__("FUN_004341cc");

int inv_ccm_source_lookup_holds(unsigned char *variable, int require_register_lookup, int force_policy, int value)
{
  unsigned int flags = *(unsigned int *)(variable + 8);
  int in = !(flags & 0x400) && !qualifier_test_lookup(variable + 24, 0x80, 2) && (!has_inline_asm_lookup || !(flags & 0x1000))
           && (force_policy || opt_24_lookup || (flags & 0x400800)) && (!require_register_lookup || class_register_free_lookup(variable + 24) != -1);
  return in == (value != 0);
}
