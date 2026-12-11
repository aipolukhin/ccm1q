/* Inverse of finish_initializer (0042d2bb), from its code: a pending aggregate initializer
   (initializer_aggregate) has its type copied out (+0x18) and, with home_frames_off, the
   statement kinds marked 0x80, else its data space added (add_data_space 3, 0 of the type's
   alignment and size, at its number's internal name: gensym of +0x0c,
   backend_type_size_bytes, type_alignment); the aggregate cleared; pending initializer
   expressions (initializer_pending_count) are gathered by a trap stub in the Linux build
   (0043208d: refused -1).  So the trace and the states give the aggregate
   (inv_finish_initializer_member: 1, 0, or -1). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int initializer_aggregate_finish __asm__("DAT_004bdc38");
extern int home_frames_off_finish __asm__("DAT_004be754");
extern int statement_kinds_seen_finish __asm__("DAT_004be7e0");

static const InvDriverCall *take(const InvDriverCall *calls, int count, int *k, int kind, unsigned int a, int any)
{
  return *k < count && calls[*k].kind == kind && (any || calls[*k].a == a) ? &calls[(*k)++] : 0;
}

int inv_finish_initializer_member(const unsigned char *aggregate_before, int pending_count, int kinds_before, const InvDriverCall *calls, int count)
{
  const InvDriverCall *type, *name, *size, *alignment, *c;
  int k = 0;
  if ( aggregate_before )
  {
    if ( !(type = take(calls, count, &k, INV_DRIVER_COPY8, 0, 1)) || type->b != (unsigned int)(aggregate_before + 24) )
      return 0;
    if ( home_frames_off_finish )
    {
      if ( statement_kinds_seen_finish != (kinds_before | 0x80) )
        return 0;
    }
    else
    {
      if ( !(name = take(calls, count, &k, INV_DRIVER_GENSYM, *(const unsigned int *)(aggregate_before + 12), 0))
           || !(size = take(calls, count, &k, INV_DRIVER_TYPE_SIZE, type->a, 0)) || !(alignment = take(calls, count, &k, INV_DRIVER_TYPE_ALIGNMENT, type->a, 0)) )
        return 0;
      if ( !(c = take(calls, count, &k, INV_DRIVER_ADD_DATA_SPACE, 3, 0)) || c->b != 0 || c->c != alignment->value || c->d != size->value || c->e != name->value )
        return 0;
    }
    if ( initializer_aggregate_finish )
      return 0;
  }
  if ( pending_count )
    return -1;   /* (the pending expressions' chunks: a trap stub) */
  return k == count;
}
