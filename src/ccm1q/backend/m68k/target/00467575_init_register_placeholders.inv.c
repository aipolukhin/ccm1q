/* Inverse of init_register_placeholders (00467575), from its code: register_masks the 24
   single bits; each of the register_count placeholders "&X&" (its letter A.. for the first
   26, a.. after) in its 3 bytes; without opt_6f register_mask_flagged 0xff0000; the value
   opt_6f.  So the words before are lost (any): the state after holds
   (inv_init_register_placeholders_holds: 1, or 0; the placeholders' other bytes kept). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_placeholders[24] __asm__("DAT_004bc490");
extern unsigned char *register_placeholders_init[] __asm__("PTR_DAT_004ac0a8");
extern unsigned char register_count_placeholders __asm__("DAT_004ac10c");
extern char opt_6f_placeholders __asm__("DAT_004be6af");
extern unsigned int register_mask_flagged_placeholders __asm__("DAT_004bcc20");
int inv_init_register_placeholders_holds(int value)
{
  int k;
  for ( k = 0; k < 24; ++k )
    if ( register_masks_placeholders[k] != 1u << k )
      return 0;
  for ( k = 0; k < register_count_placeholders; ++k )
  {
    const unsigned char *p = register_placeholders_init[k];
    if ( p[0] != '&' || p[2] != '&' || p[1] != (unsigned char)(k < 26 ? k + 'A' : k + 'a') )
      return 0;
  }
  return (opt_6f_placeholders || register_mask_flagged_placeholders == 0xff0000) && value == opt_6f_placeholders;
}
