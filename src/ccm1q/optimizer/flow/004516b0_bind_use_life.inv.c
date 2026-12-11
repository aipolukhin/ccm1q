/* Inverse of bind_use_life (004516b0), from its code: for a statement whose action is no
   asm (kind 4: +0x15) the owner's use there (find_rewrite_use, not made) with more
   routing (+0x20) than both-routing (+0x22): without a definition (+0x21) a used-before-set
   warning for a looked-up named variable of the source (ccm_source_lookup; flag 0x400000
   uninitialized intermediate under opt_27 and opt_2d, else warning_enabled of opt_19:
   noted, its flag 0x8000 set); with a definition its related indices (+0x1c chunks) set in
   a new record bitmap (bv_new of DAT_004bd664) and the binding merged by it
   (merge_record_binding at the statement's index +0x18), else the statement binding
   (statement_binding); the value the life set (set_objref_life); otherwise the use (or the
   action).  So the calls made are read off the state (calls[]: the merge with the bitmap's
   words those indices, or the statement binding, then set_objref_life with that binding;
   their effects their inverses'), the value: 1, or 0.  The warnings' own words (the 0x8000
   flag) are not followed. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int bit_masks_bind_use[32] __asm__("DAT_004a1ed0");

int inv_bind_use_life_member(const unsigned int *statement, const unsigned char *owner, const unsigned int *value, const InvDriverCall *calls, int count)
{
  const unsigned int *action = (const unsigned int *)statement[4], *use;
  const InvDriverCall *binding;
  if ( ((const unsigned char *)action)[21] == 4 )
    return !count && value == action;
  for ( use = (const unsigned int *)statement[7]; use && (use[3] || (const unsigned char *)use[4] != owner); use = (const unsigned int *)use[0] )
    ;
  if ( !use || (int)((const unsigned char *)use)[0x20] - (int)((const unsigned char *)use)[0x22] <= 0 )
    return !count && value == use;
  if ( count != 2 )
    return 0;
  binding = &calls[0];
  if ( ((const unsigned char *)use)[0x21] )
  {
    /* the merge: its incoming bitmap (still as made) the use's related indices exactly */
    static unsigned int model[4096];
    const unsigned int *chunk, *incoming = (const unsigned int *)binding->c, *v;
    unsigned int words = 0, w, k;
    if ( binding->kind != INV_DRIVER_MERGE_RECORD || binding->a != (unsigned int)owner || binding->b != statement[6] || !incoming )
      return 0;
    for ( v = incoming; v; v = (const unsigned int *)v[0] )
      words += v[1];
    if ( words > 4096 )
      return -1;
    memset(model, 0, 4 * words);
    for ( chunk = (const unsigned int *)use[7]; chunk; chunk = (const unsigned int *)chunk[0] )
    {
      int j;
      for ( j = 0; j < (int)chunk[1]; ++j )
        if ( chunk[2 + j] >> 5 >= words )
          return 0;
        else
          model[chunk[2 + j] >> 5] |= bit_masks_bind_use[chunk[2 + j] & 31];
    }
    for ( k = 0, v = incoming; v; v = (const unsigned int *)v[0] )
      for ( w = 0; w < v[1]; ++w, ++k )
        if ( v[2 + w] != model[k] )
          return 0;
  }
  else if ( binding->kind != INV_DRIVER_STATEMENT_BINDING || binding->a != (unsigned int)owner || binding->b != statement[6] )
    return 0;
  return calls[1].kind == INV_DRIVER_OBJREF && calls[1].a == (unsigned int)statement && calls[1].b == (unsigned int)owner && calls[1].c == binding->value
         && calls[1].value == (unsigned int)value;
}
