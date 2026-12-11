/* Inverse of function_pointer_conversion_check (004881c7), from its code: the two headers'
   derivations in step (copies), the pointer count v15 = 2 less one per pointer level (not
   below 0): 0 when the type runs out, the kinds differ (unless both have bit 4), or an
   array comes; at the first function level the descriptors' words (Dt the type's, Ds the
   source's): their flag 2 (isfcncd) and counts (rc, v14) decide:
     no flags: 0; one flag with a count: 3 (DAT_004b4c20) with v15, else 0; both flags and
     both counts: 3 (DAT_004b4ab8) with v15 and different counts, else 0; both flags, one
     count: the other descriptor given it (ccm_set_descriptor_count), 0; both flags, no
     count: 3 (DAT_004b4c48); one flag, no count: the flagged one's descriptor given 0, 0.
   The headers are not changed, but one descriptor word may be.  So for the state after:
   the ways (bits care/bits of the changed word before; set 0 none, 1 Dt, 2 Ds): with none
   the words after decide the value and message; Dt set before had flag 2 and no count, and
   either (Ds flagged with a count) its count went in or (Ds without flag and count) 0 did
   (inv_ccm_set_descriptor_count) — Ds alike.  A shared descriptor is never set (one word
   reads the same flag twice).  *message the message written (value 3; before any), or 0.
   Their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_kind_conversion(const InvType *header) __asm__("FUN_004856d0");
extern void __cdecl base_step_conversion(const InvType *source, InvType *destination) __asm__("FUN_00486a80");
extern unsigned int __cdecl function_descriptor_conversion(const InvType *header) __asm__("FUN_004857aa");
extern char message_conversion_count[] __asm__("DAT_004b4c20");
extern char message_conversion_mismatch[] __asm__("DAT_004b4ab8");
extern char message_conversion_none[] __asm__("DAT_004b4c48");

/* the code's decision for the words (flags and counts) */
static int decide(unsigned int wt, unsigned int ws, int v15, unsigned int *message, int *set, unsigned int *count)
{
  int ft = (wt & 2) != 0, fs = (ws & 2) != 0, v16 = ft + fs;
  unsigned int rc = (wt & 0x1fffc) >> 2, v14 = (ws & 0x1fffc) >> 2;
  *message = 0, *set = 0, *count = 0;
  if ( !v16 )
    return 0;
  if ( v16 == 1 && (v14 || rc) )
    return v15 ? (*message = (unsigned int)message_conversion_count, 3) : 0;
  if ( v16 == 2 && rc && v14 )
    return !v15 || v14 == rc ? 0 : (*message = (unsigned int)message_conversion_mismatch, 3);
  if ( v16 == 2 && rc )
    return *set = 2, *count = rc, 0;
  if ( v16 == 2 && v14 )
    return *set = 1, *count = v14, 0;
  if ( v16 == 2 )
    return *message = (unsigned int)message_conversion_none, 3;
  return *set = ft ? 1 : 2, *count = 0, 0;
}

int inv_function_pointer_conversion_check_level(const InvType *type_in, const InvType *source_in, unsigned int **dt, unsigned int **ds, int *v15)
{
  InvType type = *type_in, source = *source_in;
  int kt, ks;
  *v15 = 2;
  for ( ;; )
  {
    if ( !type.derivation_count )
      return 0;
    kt = derivation_kind_conversion(&type), ks = derivation_kind_conversion(&source);
    if ( kt != ks && (!(kt & 4) || !(ks & 4)) )
      return 0;
    if ( kt == 2 )
      break;
    if ( kt == 3 )
      return 0;
    if ( *v15 )
      --*v15;
    base_step_conversion(&type, &type), base_step_conversion(&source, &source);
  }
  *dt = (unsigned int *)function_descriptor_conversion(&type), *ds = (unsigned int *)function_descriptor_conversion(&source);
  return 1;
}

int inv_function_pointer_conversion_check(const InvType *type, const InvType *source, int value, unsigned int message_after, InvConversionWay *ways, int max)
{
  unsigned int *dt, *ds, message, count;
  int v15, set, n = 0, which;
  if ( !inv_function_pointer_conversion_check_level(type, source, &dt, &ds, &v15) )
  {
    if ( !value && max > 0 )
      ways[n].set = 0, ways[n].care = ways[n].bits = 0, ++n;
    return n;
  }
  /* no word changed: the words after decide (a set leaving its word as it was: a set way) */
  if ( decide(dt[1], ds[1], v15, &message, &set, &count) == value && !set && (!message || message == message_after) && n < max )
    ways[n].set = 0, ways[n].care = ways[n].bits = 0, ++n;
  if ( dt == ds || value )
    return n;
  for ( which = 1; which <= 2; ++which )
  {
    unsigned int other = which == 1 ? ds[1] : dt[1], after = which == 1 ? dt[1] : ds[1], requested;
    InvDescriptorCountWay set_ways[4];
    int k, m;
    /* the other's flag and count: flagged with a count (that count went in), or neither (0) */
    if ( (other & 2) && (other & 0x1fffc) )
      requested = (other & 0x1fffc) >> 2;
    else if ( !(other & 2) && !(other & 0x1fffc) )
      requested = 0;
    else
      continue;
    for ( m = inv_ccm_set_descriptor_count(after, (int)requested, set_ways), k = 0; k < m && n < max; ++k )
    {
      unsigned int care = set_ways[k].care, bits = set_ways[k].bits;
      /* before: flag 2 and no count */
      if ( ((care & 2) && !(bits & 2)) || (care & bits & 0x1fffc) )
        continue;
      ways[n].set = which, ways[n].care = care | 2 | 0x1fffc, ways[n].bits = (bits & ~0x1fffcu) | 2, ways[n].diagnostic = set_ways[k].diagnostic, ++n;
    }
  }
  return n;
}
