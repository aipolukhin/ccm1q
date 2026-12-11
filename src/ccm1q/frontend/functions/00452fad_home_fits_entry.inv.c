/* Inverse of home_fits_entry (00452fad), from its code: the home's kind (*kind_out: 1 for
   byte +0x5c 97, a register, else 2) and place (*place_out: its +0x58); a frame place
   above 0 fits (1); else the record's entry (get_ian_asn_entry): a register fits when its
   mask (register_masks DAT_004bc490) misses the entry's flags, a frame place when it plus
   the symbol's type size (sizeof_units of +0x24's +0x18) is within the entry's minimum.
   So the outs and the trace of the calls (the entry's words, the size) are a member when
   the code run on them gives them and the value (inv_home_fits_entry_member: 1, or 0;
   -1 unmodelled).  The calls' own values are their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int register_masks_fits[24] __asm__("DAT_004bc490");
int inv_home_fits_entry_member(const unsigned int *symbol, const unsigned char *home, const unsigned int *record, int kind, int place, int value,
                               const InvDriverCall *calls, int count)
{
  const InvDriverCall *entry, *size;
  if ( kind != (home[92] == 97 ? 1 : 2) || place != *(const int *)(home + 88) )
    return 0;
  if ( kind == 2 && place > 0 )
    return !count && value == 1;
  if ( count < 1 || (entry = &calls[0])->kind != INV_DRIVER_IAN_ENTRY || entry->a != (unsigned int)record )
    return 0;
  if ( kind == 1 )
  {
    if ( place < 0 || place >= 24 )
      return -1;
    return count == 1 && value == ((register_masks_fits[place] & entry->d) == 0);
  }
  if ( count != 2 || (size = &calls[1])->kind != INV_DRIVER_SIZEOF || size->a != symbol[9] + 24 )
    return 0;
  return value == ((int)size->value + place <= (int)entry->c);
}
