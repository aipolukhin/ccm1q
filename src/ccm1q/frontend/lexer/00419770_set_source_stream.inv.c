/* Inverse of set_source_stream (00419770), from its code: the source stream DAT_004b71c0
   the one given, the line DAT_004a29c8 the one given (1 for none), at a line start
   (DAT_004a29d0 1); the value the line given.  So those before are lost (any); the line
   given is the value (inv_set_source_stream_holds: 1 when the state now is so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *source_stream_set __asm__("DAT_004b71c0");
extern int source_line_set __asm__("DAT_004a29c8");
extern int line_start_set __asm__("DAT_004a29d0");
int inv_set_source_stream_holds(const void *stream, int value)
{
  return source_stream_set == stream && source_line_set == (value ? value : 1) && line_start_set == 1;
}
