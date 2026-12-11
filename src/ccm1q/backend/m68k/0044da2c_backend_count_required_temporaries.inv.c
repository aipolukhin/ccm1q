/* Inverse of backend_count_required_temporaries (0044da2c), from its code: 0 for selector
   0 or 255, else ccm_choose_temporaries of its tmpneeds lists (excluded mask, a scratch
   output).  So for a selector and a value the states are those of some full choice (a path
   of the lists, its busy classes adding up to the value; -1: none fits): a description
   per path (inv_ccm_choose_temporaries), their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void ***__cdecl tmpneeds_count(int selector) __asm__("FUN_00470e45");
extern unsigned int register_masks_count[24] __asm__("DAT_004bc490");

static int enumerate(void ***slots, int slot, unsigned int used, void **path, int value, InvTemporaries *d, int n, int max)
{
  void **rule;
  if ( n >= max )
    return n;
  if ( !slots[slot] )
    return inv_ccm_choose_temporaries(slots, path, value, &d[n]) ? n + 1 : n;
  for ( rule = slots[slot]; *rule && n < max; ++rule )
  {
    unsigned int m = register_masks_count[((unsigned char *)*rule)[6]];
    if ( m & used )
      continue;
    path[slot] = *rule;
    n = enumerate(slots, slot + 1, used | m, path, value, d, n, max);
  }
  return n;
}

int inv_backend_count_required_temporaries(int selector, int value, InvTemporaries *descriptions, int max)
{
  void ***slots, *path[9];
  if ( !selector || selector == 255 )
    return value == 0 ? -1 : 0;   /* (-1: every state) */
  slots = tmpneeds_count(selector);
  if ( value == -1 )
    return inv_ccm_choose_temporaries(slots, path, -1, &descriptions[0]);
  return enumerate(slots, 0, 0, path, value, descriptions, 0, max);
}
