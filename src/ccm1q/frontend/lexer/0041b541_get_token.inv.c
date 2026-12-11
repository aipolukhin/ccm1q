/* Inverse of get_token (0041b541), from its code: the two token buffers exchanged
   (scanned_token, spare_token); a token saved (position_saved) is given back (the flag
   cleared, the value its code, nothing scanned); else the names saved when asked
   (names_to_save), the position and name flag copied, then tokens scanned in mode 1: a '#'
   at a line's start (47 with flag 1) is a directive: the next token in mode 2: the end of
   the line (55) none, "pragma" ccm_process_pragma, "line" line_directive, another the
   "invalid #%s directive" (a trap stub: -1); then the next token; a short identifier (57,
   length at most 9) looked up as a keyword (find_hashed_name), its code when found; the value
   the code.  So the buffers before are the ones now exchanged, and the trace (the scans,
   the directive handlers' records, the keyword lookup) gives the tokens and the value
   (inv_get_token_member: 1, or 0; -1 the trap stub's case). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *scanned_token_get __asm__("DAT_004a2e1c");
int inv_get_token_member(const unsigned char *scanned_before, short value, const InvDriverCall *calls, int count)
{
  const unsigned char *token = scanned_token_get;
  int k = 0;
  short code;
  if ( token == scanned_before )
    return 0;   /* (the buffers exchanged) */
  if ( !count )   /* (a token saved: given back) */
    return value == *(const short *)token;
  for ( ;; )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_SCAN_TOKEN || calls[k].a != (unsigned int)token || calls[k].b != 1 )
      return 0;
    code = (short)calls[k++].value;
    if ( code != 47 || k >= count || calls[k].kind != INV_DRIVER_SCAN_TOKEN || calls[k].b != 2 )
      break;   /* (not a directive: its flag 1 clear, or another token) */
    code = (short)calls[k].value;
    {
      char spelling[17];
      memcpy(spelling, &calls[k].c, 12), memcpy(spelling + 12, &calls[k].out, 4), spelling[16] = 0;
      ++k;
      if ( code == 55 )
        continue;
      if ( code != 57 )
        return -1;   /* (the invalid directive: a trap stub) */
      if ( !strcmp(spelling, "pragma") )
      {
        if ( k >= count || calls[k++].kind != INV_DRIVER_PROCESS_PRAGMA )
          return 0;
      }
      else if ( !strcmp(spelling, "line") )
      {
        if ( k >= count || calls[k++].kind != INV_DRIVER_LINE_DIRECTIVE )
          return 0;
      }
      else
        return -1;
    }
  }
  if ( code == 57 && *(const unsigned short *)(token + 2) <= 9 )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_HASHED_NAME || calls[k].a != (unsigned int)(token + 16) )
      return 0;
    if ( (short)calls[k].value )
    {
      code = (short)calls[k].value;
      if ( *(const short *)token != code )
        return 0;
    }
    ++k;
  }
  return k == count && value == code;
}
