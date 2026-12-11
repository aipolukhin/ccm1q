/* Inverse of alloc_locvar (00403615), from its code: a local variable already in a
   register records the binding there and is placed (alloc_param's way); else the lookup
   (ccm_source_lookup 0, forced) and the decision (flags 0x400800, or under opt_24
   cost_threshold(kind, marker) below the score) and alloc_register_binding: placed; else
   the binding flagged 0x80 when the marker was set, the fallback (test_and_mark_binding).
   So the state after and the value give the path, by ways: (1) in a register before;
   (4) decided and placed (alloc_register_binding's state); (8) not: the fallback's value
   and owner flag, alloc_register_binding's 0 state when decided, the binding's 0x80 when
   the marker (kept) is set.  The ways (*register_id for 4). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_24_locvar __asm__("DAT_004be664");
extern int __cdecl cost_threshold_locvar(int kind, int marker) __asm__("FUN_004046e1");

static int placed(int value, int marker_after)
{
  return value == 1 ? marker_after == 1 : value == 0 && marker_after == 1;
}

static int decided(const unsigned int *binding, const unsigned char *variable, int marker)
{
  return inv_ccm_source_lookup_holds((unsigned char *)variable, 0, 1, 1) == 1
         && ((*(const unsigned int *)(variable + 8) & 0x400800) || (opt_24_locvar && cost_threshold_locvar(((const signed char *)binding)[0x31], marker) < (int)binding[18]));
}

int inv_alloc_locvar(const unsigned int *binding, const unsigned char *variable, int value, int marker_after, int *register_id)
{
  int ways = 0, marker_before = value == 1 || !placed(value, marker_after) ? marker_after : 0;
  *register_id = -1;
  if ( (signed char)variable[20] == 97 && placed(value, marker_after) && (((const unsigned char *)binding)[0x30] & 1) && ((const unsigned char *)binding)[0x5c] == 97
       && binding[22] == *(const unsigned int *)(variable + 4) )
    ways |= 1;
  if ( placed(value, marker_after) && decided(binding, variable, marker_before) && inv_alloc_register_binding(variable, binding, 1, register_id) )
    ways |= 4;
  if ( (value == 0 || value == 0x20) && (((const unsigned char *)binding[6])[0x14] & 0x20) && (!marker_after || (((const unsigned char *)binding)[0x30] & 0x80))
       && (!decided(binding, variable, marker_after) || inv_alloc_register_binding(variable, binding, 0, register_id)) )
    ways |= 8;
  return ways;
}
