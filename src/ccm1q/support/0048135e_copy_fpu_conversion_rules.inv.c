/* Inverse of copy_fpu_conversion_rules (0048135e), from its code: the rule pointers of
   fpu_conversion_rules (byte 3 of target_cpu_flags with bit 3: FINTRZ.X inline) or else of
   fpu_library_fintrz_conversion_rules (__fintrz, __fuintrz) copied into conversion_rules up
   to and with the zero; the value the slot of that zero.  So conversion_rules before is lost
   past its first slots (any); now it is the source list to its zero, and the value that
   slot (inv_copy_fpu_conversion_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *fpu_conversion_rules_inv[] __asm__("PTR_DAT_004b46a8");
extern unsigned char *fpu_library_fintrz_conversion_rules_inv[] __asm__("PTR_DAT_004b46e0");
extern unsigned char target_cpu_flags_3_inv __asm__("DAT_004bd3fc+3");
extern unsigned char *conversion_rules_inv[] __asm__("PTR_DAT_004b42d4");
int inv_copy_fpu_conversion_rules_holds(unsigned char **value)
{
  unsigned char *const *source = target_cpu_flags_3_inv & 8 ? fpu_conversion_rules_inv : fpu_library_fintrz_conversion_rules_inv;
  int k;
  for ( k = 0; source[k]; ++k )
    if ( conversion_rules_inv[k] != source[k] )
      return 0;
  return !conversion_rules_inv[k] && value == &conversion_rules_inv[k];
}
