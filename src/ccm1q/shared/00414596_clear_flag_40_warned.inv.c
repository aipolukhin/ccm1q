/* Inverse of clear_flag_40_warned (00414596), from its code: the value the word without bit
   0x40; the unreachable statement warning reported (ccm_pragma_warning) when it is enabled
   (warning_enabled(opt_19, the message)) and the bit was set.  So a value with bit 0x40 has
   no preimage; a warning reported gives the word with the bit; none gives the word without
   it, and with it too when the warning is not enabled (warning_enabled's inverse: opt_19 in
   the forced values giving 1) (inv_clear_flag_40_warned: the preimages listed in a value
   set, 1; 0 none). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_19_clear __asm__("DAT_004be659");
extern unsigned char unreachable_statement_warning_clear[] __asm__("DAT_004a2118");

int inv_clear_flag_40_warned(unsigned int value, int warned, InvValueSet *words)
{
  InvValueSet forced;
  int enabled;
  words->except = 0, words->count = 0;
  if ( value & 0x40 )
    return 0;
  inv_warning_enabled(unreachable_statement_warning_clear, 1, &forced);
  enabled = inv_ccm_is_address_register_id_value_set_has(&forced, opt_19_clear);
  if ( warned && !enabled )
    return 0;
  if ( !warned )
    words->value[words->count++] = (int)value;
  if ( warned || !enabled )
    words->value[words->count++] = (int)(value | 0x40);   /* (above the word without it: listed ascending) */
  return 1;
}
