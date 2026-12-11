/* Inverse of successor_binding (00452dad), from its code: an edge with a record (+4) gives
   the owner's binding at the record's +0x18 (find_binding_at); else by the block's branch
   kind (+0x24): 0 none; 1 the next block's (binding_or_lookup); 2, 4, 6 and 7 the
   target's (+0x28); 3 the next's given the target's; 5 the target's, then the table's
   (+0x34's +4 chunks) targets' while none; another kind the value unset (-1).  The state
   is not changed, so the trace of those calls is a member when it is the rule's and the
   value its (inv_successor_binding_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static unsigned int lookup(unsigned int block, const unsigned char *owner, unsigned int binding)
{
  const InvDriverCall *c;
  if ( trace_at >= trace_count || (c = &trace[trace_at])->kind != INV_DRIVER_BINDING_OR_LOOKUP || c->a != block || c->b != (unsigned int)owner || c->c != binding )
    return broken = 1, 0;
  return trace[trace_at++].value;
}
int inv_successor_binding_member(const unsigned int *block, const unsigned int *edge, const unsigned char *owner, unsigned int value,
                                 const InvDriverCall *calls, int count)
{
  unsigned int v = 0, k;
  const unsigned int *chunk;
  trace = calls, trace_count = count, trace_at = 0, broken = 0;
  if ( edge[1] )
    return count == 1 && calls[0].kind == INV_DRIVER_FIND_BINDING && calls[0].a == (unsigned int)owner && calls[0].b == ((const unsigned int *)edge[1])[6]
           && calls[0].value == value;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 0:
      break;
    case 1:
      v = lookup(block[0], owner, 0);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      v = lookup(block[10], owner, 0);
      break;
    case 3:
      v = lookup(block[10], owner, 0);
      v = lookup(block[0], owner, v);
      break;
    case 5:
      v = lookup(block[10], owner, 0);
      for ( chunk = (const unsigned int *)((const unsigned int *)block[13])[1]; !v && chunk && !broken; chunk = (const unsigned int *)chunk[0] )
        for ( k = 0; !v && k < chunk[1] && !broken; ++k )
          v = lookup(chunk[2 * k + 3], owner, 0);
      break;
    default:
      return -1;
  }
  return !broken && trace_at == count && value == v;
}
