/* Inverse of alias_class_merge (004840bc), from its code: for a first class 0 the second;
   for an alias class (DAT_004bc458, DAT_004bc454, 19) first the first, second the second;
   chkalias the first; else DAT_004bc454.  So for a first class and a value the second
   classes (chkalias's domain 1..21, 31 and the alias classes; 0 for a first class 0) are
   read off the rules in order: a value set. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int alias_class_a_merge __asm__("DAT_004bc458");
extern unsigned int alias_class_b_merge __asm__("DAT_004bc454");

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

void inv_alias_class_merge(int first_class, int value, InvValueSet *seconds)
{
  int alias_a = (int)alias_class_a_merge, alias_b = (int)alias_class_b_merge, s, k, special_first;
  InvValueSet aliased;
  seconds->except = 0, seconds->count = 0;
  if ( !first_class )
  {
    seconds->value[seconds->count++] = value;
    return;
  }
  special_first = first_class == alias_a || first_class == alias_b || first_class == 19;
  if ( special_first )
  {
    seconds->except = value == first_class;   /* (every second class, or none) */
    return;
  }
  if ( !inv_chkalias(first_class, 1, &aliased) )
    aliased.count = -1;   /* (a first class outside chkalias: only the alias seconds are in its domain) */
  for ( s = 1; s <= 31; s = s == 21 ? 31 : s + 1 )
  {
    int result, special_second = s == alias_a || s == alias_b || s == 19;
    if ( !special_second && aliased.count < 0 )
      continue;
    result = special_second ? s : inv_ccm_is_address_register_id_value_set_has(&aliased, s) ? first_class : alias_b;
    if ( result == value )
      seconds->value[seconds->count++] = s;
  }
  for ( k = 0; k < 2; ++k )
  {
    int a = k ? alias_b : alias_a, seen = 0, q;
    for ( q = 0; q < seconds->count; ++q )
      seen |= seconds->value[q] == a;
    if ( !seen && a == value && !(a >= 1 && (a <= 21 || a == 31)) )
      seconds->value[seconds->count++] = a;   /* (an alias class outside chkalias's domain) */
  }
  qsort(seconds->value, (unsigned int)seconds->count, sizeof(int), compare_ints);
}
