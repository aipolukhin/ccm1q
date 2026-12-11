/* Inverse of select_cpu_tables_480b70 (00480b70), from its code: by target_cpu_flags: its
   sign bit selects 4b023c (00480be4); byte 3's sign bit 4b0ef8, 4b1058, 4b11c0 (00480bf9,
   00480c2d, 00480c61); byte 1's bit 0x40 4b1d8c, 4b23a0, 4b2458, 4b105c, 4b11c4 (00480c94,
   00480ca9, 00480ce7, 00480c18, 00480c4c); then bit 0x80 of target_option_word
   select_fbcc_condition_rules (00480cbe, its value the value: none, a void function), else
   the value the word.  So the trace (the selections, each its function's address) and the
   value are a member when the flags ask for them so (inv_select_cpu_tables_480b70_member:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char target_cpu_flags_480b70[4] __asm__("DAT_004bd3fc");
extern short target_option_word_480b70 __asm__("DAT_004bd3f4");
int inv_select_cpu_tables_480b70_member(short value, const InvDriverCall *calls, int count)
{
  static const unsigned int sign[] = {0x480be4}, byte3[] = {0x480bf9, 0x480c2d, 0x480c61}, bit40[] = {0x480c94, 0x480ca9, 0x480ce7, 0x480c18, 0x480c4c};
  unsigned int want[10];
  int n = 0, k;
  if ( target_cpu_flags_480b70[0] < 0 )
    want[n++] = sign[0];
  if ( target_cpu_flags_480b70[3] < 0 )
    for ( k = 0; k < 3; ++k )
      want[n++] = byte3[k];
  if ( target_cpu_flags_480b70[1] & 0x40 )
    for ( k = 0; k < 5; ++k )
      want[n++] = bit40[k];
  if ( target_option_word_480b70 & 0x80 )   /* (select_fbcc_condition_rules last; the value its (void: the register left)) */
    want[n++] = 0x480cbe;
  else if ( value != target_option_word_480b70 )
    return 0;
  if ( count != n )
    return 0;
  for ( k = 0; k < n; ++k )
    if ( calls[k].kind != INV_DRIVER_SELECT_TABLE || calls[k].a != want[k] )
      return 0;
  return 1;
}
