/* Inverse of slide_life_window (00452810), from its code: a window of three life infos (five
   words each) moved to the position: the first the info at the position less one (the
   middle's five words when the middle's position (+0x0c) is that, else get_life_info of
   it; at position 0 only its kind 1), the middle the info at the position (the last's
   words when the last is at it, else get_life_info starting at the first's cell), the last
   get_life_info of the position plus one starting at the middle's cell; the value that
   call's.  So the window before (15 words) and the trace of the get_life_info calls are a
   member when the replay gives the calls and the copied words (inv_slide_life_window_member:
   1, or 0); each call's out is get_life_info's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *call(const unsigned int *out, unsigned int position, unsigned int start)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != INV_DRIVER_GET_LIFE || trace[trace_at].a != (unsigned int)out || trace[trace_at].b != position
       || trace[trace_at].c != start )
    return 0;
  return &trace[trace_at++];
}
int inv_slide_life_window_member(const unsigned int *window, unsigned int position, const unsigned int *before, int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *last;
  trace = calls, trace_count = count, trace_at = 0;
  if ( position )
  {
    if ( before[8] == position - 1 )
    {
      if ( memcmp(window, before + 5, 20) )
        return 0;
    }
    else if ( !call(window, position - 1, 0) )
      return 0;
  }
  else if ( window[0] != 1 || memcmp(window + 1, before + 1, 16) )
    return 0;
  if ( before[13] == position )
  {
    if ( memcmp(window + 5, before + 10, 20) )
      return 0;
  }
  else if ( !call(window + 5, position, window[1]) )
    return 0;
  return (last = call(window + 10, position + 1, window[6])) && trace_at == count && (int)last->value == value;
}
