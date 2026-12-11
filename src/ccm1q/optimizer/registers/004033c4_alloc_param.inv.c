/* Inverse of alloc_param (004033c4), from its code: a parameter variable already in a
   register (class 97: the template error under opt_29) records the binding there
   (record_allocation) and is placed (1 when the marker was set, else 0 and the marker
   set); one the lookup refuses (ccm_source_lookup 0, 0) falls back (test_and_mark_binding:
   the owner's flag 0x20, its old bit the value); else the decision (the variable flagged
   0x800 with inline asm or counts, or under opt_24 the cost thresholds below the score:
   cost_threshold(kind & 7 | 8) without a set first statement bit, cost_threshold(kind),
   each with the marker) and alloc_register_binding: placed, else the fallback.  So the
   state after and the value give the path, by ways: (1) in a register before (the binding
   recorded there; the marker before 1 for the value 1, 0 for 0 with it set now); (2) the
   lookup refused (the value the fallback's: 0 or 0x20, the owner flagged 0x20, the marker
   kept); (4) decided and placed (alloc_register_binding's state, the marker as in 1); (8)
   decided not or not placed (alloc_register_binding's 0 state), the fallback.  The ways
   (*register_id for 4). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char has_inline_asm_param __asm__("DAT_004be87c");
extern char opt_24_param __asm__("DAT_004be664");
extern int __cdecl cost_threshold_param(int kind, int marker) __asm__("FUN_004046e1");

/* the marker before a placed path (value 1: it was set; 0: it was not, set now) */
static int placed(int value, int marker_after)
{
  return value == 1 ? marker_after == 1 : value == 0 && marker_after == 1;
}

static int fallback(const unsigned int *binding, int value)
{
  return (value == 0 || value == 0x20) && (((const unsigned char *)binding[6])[0x14] & 0x20);
}

static int decided(const unsigned int *binding, const unsigned char *variable, int marker)
{
  int first_bit = 0, score = (int)binding[18], kind = ((const signed char *)binding)[0x31];
  const unsigned int *alias;
  if ( (*(const unsigned int *)(variable + 8) & 0x800) && (has_inline_asm_param || binding[14]) )
    return 1;
  if ( !opt_24_param )
    return 0;
  if ( ((const unsigned char *)binding)[0x30] & 0x20 )
  {
    for ( alias = (const unsigned int *)binding[3]; !first_bit && alias; alias = (const unsigned int *)alias[3] )
      if ( !(((const unsigned char *)alias)[0x30] & 0x81) )
        first_bit = inv_bv_test_holds((const unsigned int *)alias[11], 0, 1) == 1;
  }
  else
    first_bit = inv_bv_test_holds((const unsigned int *)binding[11], 0, 1) == 1;
  return (!first_bit && cost_threshold_param(kind & 7 | 8, marker) < score) || cost_threshold_param(kind, marker) < score;
}

int inv_alloc_param(const unsigned int *binding, const unsigned char *variable, int value, int marker_after, int *register_id)
{
  int ways = 0, marker_before = value == 1 || !placed(value, marker_after) ? marker_after : 0;
  *register_id = -1;
  if ( (signed char)variable[20] == 97 && placed(value, marker_after) && (((const unsigned char *)binding)[0x30] & 1) && ((const unsigned char *)binding)[0x5c] == 97
       && binding[22] == *(const unsigned int *)(variable + 4) )
    ways |= 1;
  if ( fallback(binding, value) && inv_ccm_source_lookup_holds((unsigned char *)variable, 0, 0, 0) == 1 )
    ways |= 2;
  if ( inv_ccm_source_lookup_holds((unsigned char *)variable, 0, 0, 1) == 1 )
  {
    if ( placed(value, marker_after) && decided(binding, variable, marker_before) && inv_alloc_register_binding(variable, binding, 1, register_id) )
      ways |= 4;
    if ( fallback(binding, value) && (!decided(binding, variable, marker_after) || inv_alloc_register_binding(variable, binding, 0, register_id)) )
      ways |= 8;
  }
  return ways;
}
