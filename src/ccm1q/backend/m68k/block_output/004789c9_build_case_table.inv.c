/* Inverse of build_case_table (004789c9), from its code: the case set's output list (+0x2c:
   head, tail, then the bounds and counters) made of one empty 128-byte block per block of
   its case list (+4: copy_block_list without copying), its unsigned bounds +0x34 from
   +0x10 and +0x38 from +0x0c, its signed ones +0x40 from +0x1c and +0x44 from +0x18, the
   count +0x3c, +0x48 and +0x4c 0; the case blocks copied and each sorted (the runtime's
   qsort with compare_case_values); then rounds: each block's trailing entries of the
   default label (the switch's +0x28) dropped, the block whose last value is the least
   (not above the start bound +0x10; the later one on a tie) gives its last entry to the
   output (15 per block), the count, the bounds (unsigned, and signed of the width +0x57:
   8, 16, else 32), +0x48 ORed with the value and +0x4c with its distance from the least
   bound; the output's last block ends the list; a work block freed.  The case list is
   kept, so the output is its function: the same rounds on copies give it.  1 when the
   output and the counters are those, 0 else; the words +0x2c..+0x53 before any. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl compare_case_values_table(const void *first, const void *second) __asm__("FUN_00478dcb");
extern void __cdecl runtime_qsort_table(void *base, unsigned int count, unsigned int width, int (__cdecl *compare)(const void *, const void *)) __asm__("FUN_004981a0");

#define CASE_BLOCKS 1024
static unsigned int entries[CASE_BLOCKS][32], counts[CASE_BLOCKS];

int inv_build_case_table(const unsigned char *switch_record, const unsigned char *case_set)
{
  const unsigned int *source, *out;
  unsigned int stats[10], default_label = *(const unsigned int *)(switch_record + 40), width_mask, sign;
  int blocks = 0, k, position = 0, width = (signed char)case_set[87];
  width_mask = width == 8 ? 0xffu : width == 16 ? 0xffffu : 0xffffffffu, sign = width == 8 ? 0x80u : width == 16 ? 0x8000u : 0x80000000u;
  for ( source = *(const unsigned int *const *)(case_set + 4); source; source = (const unsigned int *)source[0] )
  {
    if ( blocks == CASE_BLOCKS || source[1] > 15 )
      return 0;
    counts[blocks] = source[1], memcpy(entries[blocks], source + 2, 8 * source[1]);
    runtime_qsort_table(entries[blocks], counts[blocks], 8, compare_case_values_table);
    ++blocks;
  }
  stats[2] = *(const unsigned int *)(case_set + 16), stats[3] = *(const unsigned int *)(case_set + 12), stats[4] = 0;
  stats[5] = *(const unsigned int *)(case_set + 28), stats[6] = *(const unsigned int *)(case_set + 24), stats[7] = stats[8] = 0;
  out = *(const unsigned int *const *)(case_set + 44);
  for ( ;; )
  {
    int chosen = -1;
    unsigned int least = *(const unsigned int *)(case_set + 16), signed_value;
    for ( k = 0; k < blocks; ++k )
    {
      while ( counts[k] && entries[k][2 * counts[k] - 1] == default_label )
        --counts[k];
      if ( counts[k] && entries[k][2 * counts[k] - 2] <= least )
        least = entries[k][2 * counts[k] - 2], chosen = k;
    }
    if ( chosen < 0 )
      break;
    /* the output's next entry: the chosen one */
    if ( position == 15 )
    {
      if ( !out || out[1] != 15 )
        return 0;
      out = (const unsigned int *)out[0], position = 0;
    }
    if ( !out || out[2 + 2 * position] != least || out[3 + 2 * position] != entries[chosen][2 * counts[chosen] - 1] )
      return 0;
    ++position, --counts[chosen], ++stats[4];
    if ( stats[2] > least )
      stats[2] = least;
    if ( stats[3] < least )
      stats[3] = least;
    signed_value = least & width_mask;
    if ( sign & least & width_mask )
      signed_value |= ~width_mask;
    if ( (int)stats[5] > (int)signed_value )
      stats[5] = signed_value;
    if ( (int)stats[6] < (int)signed_value )
      stats[6] = signed_value;
    stats[7] |= least, stats[8] |= least - stats[2];
  }
  if ( out && (out[1] != (unsigned int)position || out[0]) )
    return 0;
  for ( k = 2; k <= 8; ++k )
    if ( *(const unsigned int *)(case_set + 44 + 4 * k) != stats[k] )
      return 0;
  return 1;
}
