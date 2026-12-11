/* Inverse of arithmetic_conversion_code (00487c47), from its code: 0 unless both headers
   are arithmetic; a base code 8, 7, 6 on either side in that order; else the integer
   promotions: the second's equal to the first's or 4 gives the first's, a first of 4 the
   second's, 37 on either side 37, int as wide as long 37, else 5.  So for the first
   header's features (arithmetic, base code, promotion) and a code: the second header's
   (arithmetic or not, its base codes, for integer codes its promotions): 1, or 0 when no
   second gives it. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short int_width_conversion __asm__("DAT_004bdb88");
extern short long_width_conversion __asm__("DAT_004bdb8a");

static int compare_ints_conversion(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

static void set_of(InvValueSet *s, int except, int a, int b, int c)
{
  s->except = except, s->count = 0;
  if ( a >= 0 )
    s->value[s->count++] = a;
  if ( b >= 0 )
    s->value[s->count++] = b;
  if ( c >= 0 )
    s->value[s->count++] = c;
}

int inv_arithmetic_conversion_code(int first_arithmetic, int first_base, int first_promotion, int code, InvConversionSecond *second)
{
  int p1 = first_promotion, results[3], values[3] = {p1, 4, 37}, rest, k, q, listed[3], n = 0, except_n = 0, excluded[3];
  memset(second, 0, sizeof(*second));
  if ( !first_arithmetic )
    return second->any_second = 1, code == 0;
  if ( code == 0 )
    return second->arithmetic = 0, 1;
  second->arithmetic = 1;
  if ( code == 8 )
    return set_of(&second->base_codes, first_base == 8, first_base == 8 ? -1 : 8, -1, -1), 1;
  if ( first_base == 8 )
    return 0;
  if ( code == 7 )
    return set_of(&second->base_codes, 1, first_base == 7 ? 8 : -1, -1, -1), first_base == 7 ? 1 : (set_of(&second->base_codes, 0, 7, -1, -1), 1);
  if ( first_base == 7 )
    return 0;
  if ( code == 6 )
    return first_base == 6 ? (set_of(&second->base_codes, 1, 7, 8, -1), 1) : (set_of(&second->base_codes, 0, 6, -1, -1), 1);
  if ( first_base == 6 )
    return 0;
  /* integer codes: the second's base code not 6, 7, 8; its promotion by the rules */
  set_of(&second->base_codes, 1, 6, 7, 8);
  second->use_promotions = 1;
  rest = p1 == 4 ? -1 : p1 == 37 ? 37 : int_width_conversion == long_width_conversion ? 37 : 5;
  for ( k = 0; k < 3; ++k )
  {
    int p2 = values[k];
    results[k] = p2 == p1 || p2 == 4 ? p1 : p1 == 4 ? p2 : p1 == 37 || p2 == 37 ? 37 : rest;
  }
  if ( p1 == 4 )
  {
    /* every second's promotion is the code */
    set_of(&second->promotions, 0, code, -1, -1);
    return 1;
  }
  for ( k = 0; k < 3; ++k )
  {
    int seen = 0;
    for ( q = 0; q < k; ++q )
      seen |= values[q] == values[k];
    if ( seen )
      continue;
    if ( results[k] == code )
      listed[n++] = values[k];
    else
      excluded[except_n++] = values[k];
  }
  if ( rest == code )
    set_of(&second->promotions, 1, except_n > 0 ? excluded[0] : -1, except_n > 1 ? excluded[1] : -1, except_n > 2 ? excluded[2] : -1);
  else
    set_of(&second->promotions, 0, n > 0 ? listed[0] : -1, n > 1 ? listed[1] : -1, n > 2 ? listed[2] : -1);
  qsort(second->promotions.value, (unsigned int)second->promotions.count, sizeof(int), compare_ints_conversion);
  return second->promotions.except || second->promotions.count;
}
