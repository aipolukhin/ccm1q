/* Inverse of absorb_open_spills (00481783), from its code: the bound lowered to the closed
   spill records' (DAT_004b9d20) lowest offset (+0x10); then again and again the open record
   (DAT_004b9d38, by +0) of the lowest offset below 0 (the first of them): with a delta
   (+0x14), its offset plus the delta within the bound and the offset the one given, the
   offset grown by the delta and the record unlinked (spill_list_unlink); the value the
   offset.  So the open records before (their offsets and deltas) and the trace of the
   unlink calls are a member when the replay on a model of the list gives the calls, the
   list now and the value (inv_absorb_open_spills_member: 1, or 0; -1 past the model).
   The unlinks' effects are spill_list_unlink's inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const InvSpillRecord *closed_spills_absorb __asm__("DAT_004b9d20");
extern const InvSpillRecord *open_spills_absorb __asm__("DAT_004b9d38");
#define RECORDS 4096
static const InvSpillRecord *alive[RECORDS];
int inv_absorb_open_spills_member(int offset, int bound, int value, const InvSpillRecord *const *open_before, int open_count, const InvDriverCall *calls, int count)
{
  const InvSpillRecord *r;
  int n = open_count, at = 0, k, moved;
  if ( n > RECORDS )
    return -1;
  for ( r = closed_spills_absorb; r; r = r->next )
    if ( r->stack_offset < bound )
      bound = r->stack_offset;
  for ( k = 0; k < n; ++k )
    alive[k] = open_before[k];
  do
  {
    int low = 0, delta = 0, chosen = -1;
    moved = 0;
    for ( k = 0; k < n; ++k )
      if ( alive[k]->stack_offset < low )
        chosen = k, low = alive[k]->stack_offset, delta = alive[k]->stack_delta;
    if ( delta && low + delta <= bound && offset == low )
    {
      if ( at >= count || calls[at].kind != INV_DRIVER_UNLINK || calls[at].a != (unsigned int)alive[chosen] )
        return 0;
      ++at, offset += delta, moved = 1;
      for ( k = chosen; k + 1 < n; ++k )
        alive[k] = alive[k + 1];
      --n;
    }
  }
  while ( moved );
  for ( r = open_spills_absorb, k = 0; r; r = r->next, ++k )
    if ( k >= n || r != alive[k] )
      return 0;
  return k == n && at == count && value == offset;
}
