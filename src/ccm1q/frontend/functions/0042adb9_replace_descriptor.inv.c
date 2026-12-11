/* Inverse of replace_descriptor (0042adb9), from its code: along the symbols (by +0) each
   named one (flag 0x40 at +8) has its type (+0x18) copied and walked: the derivation kind
   (ccm_derivation_kind) of each step until none, a function step (2, 16..19) asked its
   descriptor (ccm_function_descriptor) and, when it is the old one, its entry 0 set to the
   kind and the new descriptor (set_derivation_at); a step taken (ccm_header_base_step);
   then a struct, union or enum base (kind 9, 10, 12 of the kind byte) the same with kind
   0; the value 0.  The entries set are in the type's own tables (the copy shares them).
   So the trace of those calls (the kinds, the descriptors, the sets) is a member when it
   is the walk's (inv_replace_descriptor_member: 1, or 0); each set's effect is
   set_derivation_at's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *expect(int kind, unsigned int header)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != header )
    return 0;
  return &trace[trace_at++];
}
static int described(unsigned int header, int kind, unsigned int old_descriptor, unsigned int new_descriptor)
{
  const InvDriverCall *d = expect(INV_DRIVER_DESCRIPTOR, header), *s;
  if ( !d )
    return 0;
  if ( d->value != old_descriptor )
    return 1;
  s = expect(INV_DRIVER_SET_DERIVATION_AT, header);
  return s && s->b == 0 && (int)s->c == kind && s->d == new_descriptor;
}
int inv_replace_descriptor_member(const unsigned int *symbols, unsigned int new_descriptor, unsigned int old_descriptor, int value,
                                  const InvDriverCall *calls, int count)
{
  const unsigned int *symbol;
  trace = calls, trace_count = count, trace_at = 0;
  if ( value )
    return 0;
  for ( symbol = symbols; symbol; symbol = (const unsigned int *)symbol[0] )
  {
    unsigned int header;
    int kind, base;
    if ( !(symbol[2] & 0x40) )
      continue;
    if ( trace_at >= count || calls[trace_at].kind != INV_DRIVER_DERIVATION_KIND0 )
      return 0;
    header = calls[trace_at].a;   /* (the local copy's address, the same for the symbol's walk) */
    for ( ;; )
    {
      const InvDriverCall *k = expect(INV_DRIVER_DERIVATION_KIND0, header);
      if ( !k )
        return 0;
      if ( !(kind = (int)k->value) )
        break;
      if ( (kind == 2 || (kind >= 16 && kind <= 19)) && !described(header, kind, old_descriptor, new_descriptor) )
        return 0;
    }
    base = ((const unsigned char *)symbol)[24] & 15;
    if ( base >= 9 && (base <= 10 || base == 12) && !described(header, 0, old_descriptor, new_descriptor) )
      return 0;
  }
  return trace_at == count;
}
