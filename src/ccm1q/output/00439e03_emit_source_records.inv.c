/* Inverse of emit_source_records (00439e03), from its code: toobj of the unit's source symbol
   (internal_symbol_head), the symbol marked (+8 bit 8); the next symbol (+0), when it is a
   directory one (class 101, +0x14) not marked, gets toobj too and the mark, the value it; else
   the value the next symbol when a marked directory one, its class when another, 0 for none.
   So the trace (toobj's records) tells whether the directory symbol was marked before (the
   mark now set either way) (inv_emit_source_records_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *internal_symbol_head_source __asm__("DAT_004bcc28");

int inv_emit_source_records_member(int value, const InvDriverCall *calls, int count)
{
  const unsigned char *source = internal_symbol_head_source, *directory;
  int k = 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_TOOBJ || calls[k].a != (unsigned int)source || calls[k].b != 0 || !(source[8] & 8) )
    return 0;
  ++k;
  if ( !(directory = *(const unsigned char *const *)source) )
    return k == count && !value;
  if ( (signed char)directory[20] != 101 )
    return k == count && value == (signed char)directory[20];
  if ( !(directory[8] & 8) )
    return 0;
  if ( k < count && calls[k].kind == INV_DRIVER_TOOBJ && calls[k].a == (unsigned int)directory && calls[k].b == 0 )   /* (not marked before) */
    ++k;
  return k == count && value == (int)(unsigned int)directory;
}
