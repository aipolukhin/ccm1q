/* Inverse of is_single_bit_in (0040cfb8), from its code: 1 when the candidate is one of
   sign_bit_masks[low_width + 1 .. high_width] (the bits 1 << low_width .. 1 << (high_width
   - 1)), else 0.  So 1 has those masks, 0 every other candidate. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int sign_bit_masks_single[34] __asm__("DAT_004b54c8");

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

void inv_is_single_bit_in(int low_width, int high_width, int value, InvValueSet *candidates)
{
  int width;
  candidates->except = !value, candidates->count = 0;
  for ( width = low_width + 1; width <= high_width && candidates->count < INV_VALUES; ++width )
    candidates->value[candidates->count++] = sign_bit_masks_single[width];
  qsort(candidates->value, (unsigned int)candidates->count, sizeof(int), compare_ints);
}
