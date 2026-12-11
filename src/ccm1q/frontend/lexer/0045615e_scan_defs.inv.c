/* Inverse of scan_defs (0045615e), from its code: no bitmap at +0x54 of the second: 3;
   else over the set bits of it ANDed with the first's +0x20 (a copy: bv_and, bv_next_set)
   the definition handles (get_def_handle; none the template error), the flagged ones
   (+0x14 byte) skipped: one whose owner is on the current record's list (DAT_004b86a8): the
   first such with no other before, by its slot's +0x48 byte (0 the template error, then
   1; 1: 1; 3: 3; else on), a second or one after another: 3; one not on the list after a
   listed one: 3; the value 2 when nothing decided it otherwise.  So the value is read by
   the same scan (inv_scan_defs_holds; the copy only memory). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_record_scan __asm__("DAT_004b86a8");

int inv_scan_defs_holds(const unsigned int *first, const unsigned int *second, int value)
{
  const unsigned int *a = (const unsigned int *)second[21], *b = (const unsigned int *)first[8];
  int result = 2, others = 0, listed = 0;
  unsigned int base = 0, w;
  if ( !a )
    return value == 3;
  for ( ; a && b; a = (const unsigned int *)a[0], b = (const unsigned int *)b[0] )
    for ( w = 0; w < a[1]; ++w, base += 32 )
    {
      unsigned int bits = a[2 + w] & b[2 + w];
      while ( bits )
      {
        unsigned int event = base + (unsigned int)__builtin_ctz(bits);
        const unsigned char *handle;
        bits &= bits - 1;
        {
          /* get_def_handle's lookup (the template error for none) */
          extern unsigned char *definition_handles_scan __asm__("DAT_004b85e8");
          const unsigned char *chunk = definition_handles_scan;
          unsigned int index = event;
          while ( chunk && *(const unsigned short *)(chunk + 4) <= index )
            index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
          if ( !chunk )
            return -1;
          handle = ((const unsigned char *const *)(chunk + 8))[index];
        }
        if ( !handle )
          return -1;
        if ( handle[20] )
          continue;
        if ( inv_list_contains_holds(current_record_scan, *(const unsigned int *const *)(handle + 12), 1) == 1 )
        {
          int state;
          if ( ++listed > 1 || others )
            return value == 3;
          state = (*(const unsigned char *const *)(handle + 16))[72];
          if ( state == 0 || state == 1 )
            result = 1;
          else if ( state == 3 )
            return value == 3;
        }
        else
        {
          ++others;
          if ( listed )
            return value == 3;
        }
      }
    }
  return value == result;
}
