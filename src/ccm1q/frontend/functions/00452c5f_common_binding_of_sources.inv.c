/* Inverse of common_binding_of_sources (00452c5f), from its code: a use with a record (+8)
   gives the owner's first-list binding at the record's +0x18 (find_binding_at); else
   along the item's sources (+0x60 chunks: count +4 halfword, entries from +8) each one's
   binding at its +0x1c record's +0x18 (find_binding_at); one found or a source not the
   item counts: the first such gives the binding, a later one with none or another
   location (+0x58, +0x5c) the value 0; the value the first's.  The state is not changed,
   so the trace of the find_binding_at calls (their values) is a member when it is the
   walk's and the value its (inv_common_binding_of_sources_member: 1, or 0); the calls'
   values are find_binding_at's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const unsigned int *found(const unsigned char *owner, unsigned int position, int *ok)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != INV_DRIVER_FIND_BINDING || trace[trace_at].a != (unsigned int)owner || trace[trace_at].b != position )
    return *ok = 0, (const unsigned int *)0;
  return (const unsigned int *)trace[trace_at++].value;
}
int inv_common_binding_of_sources_member(const unsigned int *item, const unsigned int *use, const unsigned char *owner, const unsigned int *value,
                                         const InvDriverCall *calls, int count)
{
  const unsigned int *chunk, *first = 0;
  int ok = 1, any = 0, k;
  trace = calls, trace_count = count, trace_at = 0;
  if ( use[2] )
  {
    const unsigned int *b = found(owner, ((const unsigned int *)use[2])[6], &ok);
    return ok && trace_at == count && value == b;
  }
  for ( chunk = (const unsigned int *)item[24]; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( k = 0; k < ((const unsigned short *)chunk)[2]; ++k )
    {
      const unsigned int *source = (const unsigned int *)chunk[k + 2], *b = found(owner, ((const unsigned int *)source[7])[6], &ok);
      if ( !ok )
        return 0;
      if ( !b && source == item )
        continue;
      if ( !any )
        first = b, any = 1;
      else if ( !first || !b || first[22] != b[22] || ((const unsigned char *)first)[92] != ((const unsigned char *)b)[92] )
        return trace_at == count && value == 0;
    }
  return trace_at == count && value == first;
}
