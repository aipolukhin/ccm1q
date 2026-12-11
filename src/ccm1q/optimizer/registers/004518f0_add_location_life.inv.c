/* Inverse of add_location_life (004518f0), from its code: add_sclife of the variable with
   the home kind and value at the event (no action flag); a record made or rewritten: for a
   variable flagged 8 (+8) the record's flag 8 set, the value the record; else
   add_lifetime_label of the record at its event (+0x2c) with the home kind and value, the
   value the label.  So the value gives, by ways: (1) the record (the variable flagged 8:
   its flag 8 set, before any), add_sclife's ways for it (*s); (2) the label: its payload
   the record (add_sclife's ways), the home kind and value (inv_add_lifetime_label_holds
   at the record's event: *label_ways, *home_value, *home); (4) 0: add_sclife kept the
   event's record (inv_add_sclife_kept), the home kind 0.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_location_life(const unsigned char *variable, const unsigned char *value, unsigned int event_index, InvSclife *s, int *label_ways, int *home_value,
                          const unsigned char **home)
{
  int ways = 0;
  *label_ways = 0, *home_value = 0, *home = 0;
  memset(s, 0, sizeof(*s));
  if ( !value )
    return inv_add_sclife_kept(variable, event_index) ? 4 : 0;
  if ( variable[8] & 8 )
    return (*(const unsigned int *)(value + 8) & 8) && inv_add_sclife_masked(variable, (const unsigned int *)value, s, 8) ? 1 : 0;
  if ( value[0x15] == 5 && inv_add_sclife(variable, *(const unsigned int *const *)(value + 0x18), s)
       && (*label_ways = inv_add_lifetime_label_holds(value, (*(const unsigned int *const *)(value + 0x18))[11], variable, home_value, home)) )
    ways |= 2;
  return ways;
}
