/* Inverse of listing_source_line (00419406), from its code: with the listing flag
   (DAT_004a3a50) and an output file (DAT_004a26c0) the line (not -1) offset by
   DAT_004a3a44; past the last listed one (DAT_004a3a48, compared unsigned) it is added
   (add_listing_line, the value its); else the value the line (offset), or without the
   flag or the file the flag byte.  So the trace (the add_listing_line call or none) is a
   member when it is that rule's and the value its (inv_listing_source_line_member: 1, or
   0); the call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char listing_flag_source __asm__("DAT_004a3a50");
extern const void *asm_output_source __asm__("DAT_004a26c0");
extern unsigned int line_offset_source __asm__("DAT_004a3a44");
extern unsigned int last_listed_source __asm__("DAT_004a3a48");
int inv_listing_source_line_member(unsigned int line, unsigned int value, const InvDriverCall *calls, int count)
{
  if ( !listing_flag_source || !asm_output_source )
    return !count && value == (unsigned int)(int)listing_flag_source;
  if ( line != 0xffffffffu )
    line += line_offset_source;
  if ( last_listed_source < line )
    return count == 1 && calls[0].kind == INV_DRIVER_LISTING && calls[0].a == line && calls[0].value == value;
  return !count && value == line;
}
