/* Inverse of ccm_install_internal_symbol (00445390), from its code: along the symbol's hash
   chain (+0x20) the entries of a level (+0x10 halfword) not below the given; with one,
   the last of them (v3): the symbol's bucket (identifier_hash of its name +0x30) the
   chain's first, the symbol put after v3 (its +0x20 v3's, v3's it), the value the symbol;
   none: nothing changed, the value the first entry (or 0).  So the trace (identifier_hash
   with its value when moved) and the chain now give: moved, the bucket's head now the
   symbol's +0x20 before (the bucket before lost), v3 the symbol's predecessor on the
   bucket's chain now, every entry to it of a level not below, the symbol's +0x20 none or
   below; not moved, the value its +0x20 (none or below).  inv_ccm_install_internal_symbol_member:
   1 when so, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int *identifier_buckets_install[256] __asm__("DAT_004bc820");
static int below(const unsigned int *entry, int level)
{
  return !entry || ((const unsigned short *)entry)[8] < level;
}
int inv_ccm_install_internal_symbol_member(const unsigned int *symbol, int level, const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *entry;
  if ( !count )
    return value == (const unsigned int *)symbol[8] && below(value, level);
  if ( count != 1 || calls[0].kind != INV_DRIVER_HASH || calls[0].a != (unsigned int)(symbol + 12) || calls[0].value >= 256 || value != symbol )
    return 0;
  for ( entry = identifier_buckets_install[calls[0].value]; entry && (const unsigned int *)entry[8] != symbol; entry = (const unsigned int *)entry[8] )
    if ( below(entry, level) )
      return 0;
  return entry && !below(entry, level) && below((const unsigned int *)symbol[8], level);
}
