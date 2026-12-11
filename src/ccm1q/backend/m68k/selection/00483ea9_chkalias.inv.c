/* Inverse of chkalias (00483ea9), from its code: second classes 1..21 and 31 (others an
   internal error, which exits); 1 when either class is DAT_004bc458, DAT_004bc454 or 19,
   else when the second is in the first's switch group ({c} for 1, 8..12, 20, 21, 31;
   {4, 5}, {6, 7}, {13, 16}, {14, 17}, {15, 18}); first classes outside the switch are an
   internal error.  So for a first class the second classes giving a value (0 when the
   first class is outside). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int alias_class_a __asm__("DAT_004bc458");
extern unsigned int alias_class_b __asm__("DAT_004bc454");

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

int inv_chkalias(int first, int value, InvValueSet *seconds)
{
  static const int pairs[][2] = {{4, 5}, {6, 7}, {13, 16}, {14, 17}, {15, 18}};
  int group[2], g = 0, k, s, any = first == (int)alias_class_a || first == (int)alias_class_b || first == 19;
  seconds->except = 0, seconds->count = 0;
  if ( !any )
  {
    if ( (first >= 8 && first <= 12) || first == 1 || first == 20 || first == 21 || first == 31 )
      group[g++] = first;
    for ( k = 0; k < 5; ++k )
      if ( first == pairs[k][0] || first == pairs[k][1] )
        group[g++] = pairs[k][0], group[g++] = pairs[k][1];
    if ( !g )
      return 0;
  }
  for ( s = 1; s <= 31; s = s == 21 ? 31 : s + 1 )
  {
    int one = any || s == (int)alias_class_a || s == (int)alias_class_b || s == 19;
    for ( k = 0; k < g && !one; ++k )
      one = s == group[k];
    if ( one == (value != 0) )
      seconds->value[seconds->count++] = s;
  }
  qsort(seconds->value, (unsigned int)seconds->count, sizeof(int), compare_ints);
  return 1;
}
