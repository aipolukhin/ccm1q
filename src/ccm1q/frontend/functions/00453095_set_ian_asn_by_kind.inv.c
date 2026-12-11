/* Inverse of set_ian_asn_by_kind (00453095), from its code: kind 1: set_ian_asn of the
   record with minimum 0 and the index's register mask (register_masks DAT_004bc490);
   another kind: with the index as the minimum and no flags; the value set_ian_asn's.  So
   the one call made (its record, minimum, flags, value) gives the family: kind 1 and an
   index whose mask is the flags (minimum 0), or another kind with the index the minimum
   (flags 0) (inv_set_ian_asn_by_kind_member: 1 when the arguments are of it, 0 not); the
   call's effects are set_ian_asn's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_by_kind[24] __asm__("DAT_004bc490");
int inv_set_ian_asn_by_kind_member(unsigned int record, int kind, int index, unsigned int value, unsigned int call_record, int call_minimum, unsigned int call_flags, unsigned int call_value)
{
  if ( call_record != record || call_value != value )
    return 0;
  if ( kind == 1 )
    return index >= 0 && index < 24 && call_minimum == 0 && call_flags == register_masks_by_kind[index];
  return call_minimum == index && call_flags == 0;
}
