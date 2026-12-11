/* Inverse of backend_query_type_selector (0046fea0), from its code: the size (bytes) and
   whether the type is "unaligned" (alignment 1, or an odd size): unaligned sizes 1..4 give
   themselves, others 48 (up to 0x10000) or 49; aligned (alignment not 1, even size) 2, 4,
   6, 8, 10, 12, 16 give 18..32, other multiples of 4 50 (up to 0x40000) or 51, other even
   sizes 52 (up to 262146) or 53.  So a selector gives its size set: *unaligned, an exact
   size, or a residue class (modulus 4 / 2) over [*low, *high] without the listed sizes;
   the types by their size (backend_type_size_bytes) and alignment (type_alignment). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_backend_query_type_selector(int value, InvSelectorSizes *s)
{
  static const int aligned[7][2] = {{18, 2}, {20, 4}, {22, 6}, {24, 8}, {26, 10}, {28, 12}, {32, 16}};
  int k;
  memset(s, 0, sizeof(*s)), s->exact = -1, s->modulus = 1;
  if ( value >= 1 && value <= 4 )
    return s->unaligned = 1, s->exact = value, 1;
  if ( value == 48 || value == 49 )
  {
    s->unaligned = 1, s->low = value == 48 ? (int)0x80000000 : 0x10001, s->high = value == 48 ? 0x10000 : 0x7fffffff;
    for ( k = 1; k <= 4; ++k )
      s->excluded[s->excluded_count++] = k;
    return 1;
  }
  for ( k = 0; k < 7; ++k )
    if ( aligned[k][0] == value )
      return s->unaligned = 0, s->exact = aligned[k][1], 1;
  if ( value == 50 || value == 51 )
  {
    s->modulus = 4, s->residue = 0, s->low = value == 50 ? (int)0x80000000 : 0x40001, s->high = value == 50 ? 0x40000 : 0x7fffffff;
    s->excluded[0] = 4, s->excluded[1] = 8, s->excluded[2] = 12, s->excluded[3] = 16, s->excluded_count = 4;
    return 1;
  }
  if ( value == 52 || value == 53 )
  {
    s->modulus = 4, s->residue = 2, s->low = value == 52 ? (int)0x80000000 : 262147, s->high = value == 52 ? 262146 : 0x7fffffff;
    s->excluded[0] = 2, s->excluded[1] = 6, s->excluded[2] = 10, s->excluded_count = 3;
    return 1;
  }
  return 0;
}

int inv_backend_query_type_selector_sizes_hold(const InvSelectorSizes *s, int size, int alignment)
{
  int unaligned = alignment == 1 || (size & 1), k;
  if ( unaligned != s->unaligned )
    return 0;
  if ( s->exact >= 0 )
    return size == s->exact;
  for ( k = 0; k < s->excluded_count; ++k )
    if ( size == s->excluded[k] )
      return 0;
  return size >= s->low && size <= s->high && (s->modulus == 1 || (size & (s->modulus - 1)) == s->residue);
}
