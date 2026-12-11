/* Inverse of home_unused_by_sources (00453491), from its code: the home's class 97 for kind
   1 (a register), else 96; a use with a record (+8): 0 for a use +0x18 of 1, else 1 unless
   the record's binding (find_binding_at at its +0x18) sits at the home (location +0x58 the
   place, +0x5c the class); else with sources (the item's +0x60 chunks) 0 when one's
   binding (at its +0x1c record's +0x18) sits there, else 1; neither 0.  The state is not
   changed, so the trace of the find_binding_at calls is a member when it is the walk's
   and the value its (inv_home_unused_by_sources_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static int found(const unsigned char *owner, unsigned int position, const unsigned int **binding)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != INV_DRIVER_FIND_BINDING || trace[trace_at].a != (unsigned int)owner || trace[trace_at].b != position )
    return 0;
  *binding = (const unsigned int *)trace[trace_at++].value;
  return 1;
}
static int at_home(const unsigned int *binding, unsigned int place, signed char home_class)
{
  return binding && binding[22] == place && ((const signed char *)binding)[92] == home_class;
}
int inv_home_unused_by_sources_member(const unsigned int *item, const unsigned int *use, const unsigned char *owner, int kind, unsigned int place, int value,
                                      const InvDriverCall *calls, int count)
{
  signed char home_class = kind == 1 ? 97 : 96;
  const unsigned int *binding, *chunk;
  int k;
  trace = calls, trace_count = count, trace_at = 0;
  if ( use[2] )
  {
    if ( use[6] == 1 )
      return !count && value == 0;
    return found(owner, ((const unsigned int *)use[2])[6], &binding) && trace_at == count && value == !at_home(binding, place, home_class);
  }
  if ( !item[24] )
    return !count && value == 0;
  for ( chunk = (const unsigned int *)item[24]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( k = 0; k < ((const unsigned short *)chunk)[2]; ++k )
    {
      if ( !found(owner, ((const unsigned int *)((const unsigned int *)chunk[k + 2])[7])[6], &binding) )
        return 0;
      if ( at_home(binding, place, home_class) )
        return trace_at == count && value == 0;
    }
  return trace_at == count && value == 1;
}
