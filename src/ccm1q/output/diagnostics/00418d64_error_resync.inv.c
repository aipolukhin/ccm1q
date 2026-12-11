/* Inverse of error_resync (00418d64), from its code: unless opt_3f, more than 128 errors abort
   the compile once (compile_abort_reported set, "compile aborted": a trap stub, -1; then the
   longjmp); the value so far opt_3f, or the reported flag; with flag 0x1000 the tokens are
   read (next_token) up to the first end (63), ';' (32) or '}' (40), the value the last.  So
   the trace (the tokens' records) and the state give the value
   (inv_error_resync_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_3f_resync __asm__("DAT_004be67f");
extern int error_count_resync __asm__("DAT_004b58c4");
extern char compile_abort_reported_resync __asm__("DAT_004a2954");
int inv_error_resync_member(short resync_flags, int value, const InvDriverCall *calls, int count)
{
  int result = opt_3f_resync, k;
  if ( !opt_3f_resync && error_count_resync > 128 )
  {
    if ( !compile_abort_reported_resync )
      return -1;
    result = compile_abort_reported_resync;
  }
  if ( !(resync_flags & 0x1000) )
    return count == 0 && value == result;
  for ( k = 0; k < count; ++k )
  {
    if ( calls[k].kind != INV_DRIVER_NEXT_TOKEN )
      return 0;
    result = (int)calls[k].value;
    if ( result == 63 || result == 32 || result == 40 )
      return k + 1 == count && value == result;
  }
  return 0;
}
