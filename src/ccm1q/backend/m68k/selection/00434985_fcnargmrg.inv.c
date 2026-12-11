/* Inverse of fcnargmrg (00434985), from its code: the descriptors of the two function
   headers (D1 the first's, D2 the second's; none: a template error, then a fault), the
   category code(D2's word) | 8 * code(D1's word) (descriptor_class_code: bit 0, 4 * bit 1,
   2 more with a count) and by it D2's word:
     0 1 8 9 36 39 54: kept; 6 14 38 62: template error "xxxCBp", kept; 55 63: a count
     mismatch reported (0048e270), kept; another: template error "bad category", kept;
     4: the word D2+8 points to loses bit 1, then ccm_set_descriptor_count(0);
     7 12 15: bit 1 cleared, then the count 0 set; 32: the word 2;
     48: the word 2, then D1's count (read then) set; 52 60: D1's count (read then) set;
     56 57: bit 1 set, then D1's count (read at the start) set;
     33 49: D2's parameters' bytes (parameter_bytes: their layout, not read from the words
     here; *unmodelled).
   So for D2's word after the ways give its word before (care/bits, a count nonzero or
   zero as its category says), the category and the reports; for 4 the pointed word's bit 1
   before any.  D1 = D2 is read as one word throughout.  Their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int __cdecl function_descriptor_merge(const InvType *header) __asm__("FUN_004857aa");

static unsigned int class_code(unsigned int word)
{
  return (word & 1) + 4 * ((word & 2) >> 1) - 2 * ((word & 0x1fffc) == 0) + 2;
}

/* the word before of category k2 within (care, bits): bit 0, bit 1 and the count's being */
static int put(InvMergeWay *ways, int n, int max, unsigned int care, unsigned int bits, int k2, int code, int report, int pointed_bit_any)
{
  unsigned int b0 = (unsigned int)k2 & 1, b1 = (unsigned int)k2 >> 2 & 1;
  int nonzero = (k2 & 2) != 0;
  if ( n >= max || ((care & 1) && (bits & 1) != b0) || ((care & 2) && ((bits >> 1) & 1) != b1) )
    return n;
  care |= 3, bits = (bits & ~3u) | b0 | b1 << 1;
  if ( !nonzero )
  {
    if ( care & bits & 0x1fffc )
      return n;
    care |= 0x1fffc, bits &= ~0x1fffcu;
  }
  else if ( (care & 0x1fffc) == 0x1fffc && !(bits & 0x1fffc) )
    return n;
  ways[n].care = care, ways[n].bits = bits, ways[n].count_nonzero = nonzero, ways[n].code = code, ways[n].report = report, ways[n].pointed_bit_any = pointed_bit_any;
  return n + 1;
}

/* the words before W giving `after` through ccm_set_descriptor_count(W, requested) */
static int through_set(InvMergeWay *ways, int n, int max, unsigned int after, int requested, int k2, int code, int clear_bit1_first, int set_bit1_first)
{
  InvDescriptorCountWay set_ways[4];
  int m = inv_ccm_set_descriptor_count(after, requested, set_ways), k;
  for ( k = 0; k < m; ++k )
  {
    unsigned int care = set_ways[k].care, bits = set_ways[k].bits;
    int report = set_ways[k].diagnostic ? 2 : 0;
    if ( clear_bit1_first )
    {
      /* (the word given to the set had bit 1 clear; before: bit 1 any) */
      if ( (care & 2) && (bits & 2) )
        continue;
      care &= ~2u, bits &= ~2u;
    }
    if ( set_bit1_first )
    {
      if ( (care & 2) && !(bits & 2) )
        continue;
      care &= ~2u, bits &= ~2u;
    }
    n = put(ways, n, max, care, bits, k2, code, report, 0);
  }
  return n;
}

int inv_fcnargmrg(const InvType *first, const InvType *second, InvMergeWay *ways, int max, int *unmodelled)
{
  unsigned int *d1 = (unsigned int *)function_descriptor_merge(first), *d2 = (unsigned int *)function_descriptor_merge(second), after, w1;
  int k2, code, n = 0, shared;
  *unmodelled = 0;
  if ( !d1 || !d2 )
    return 0;
  after = d2[1], shared = d1 == d2, w1 = d1[1];
  for ( k2 = 0; k2 < 8; ++k2 )   /* (the category of D2's word before: the code's switch reads it) */
  {
    int k1 = shared ? -1 : (int)class_code(w1);
    unsigned int c1 = (w1 & 0x1fffc) >> 2;
    if ( shared )
    {
      /* one word: its category both halves; the counts read from it as it is then */
      code = k2 | 8 * k2;
      switch ( code )
      {
        case 0: case 9: case 54:
          n = put(ways, n, max, 0xffffffffu, after, k2, code, 0, 0);
          break;
        case 36:
          n = put(ways, n, max, 0xffffffffu, after, k2, code, 0, 0);
          break;
        case 63:
          n = put(ways, n, max, 0xffffffffu, after, k2, code, 0, 0);
          break;
        case 18: case 27: case 45:
          n = put(ways, n, max, 0xffffffffu, after, k2, code, 1, 0);   /* (bad category) */
          break;
      }
      continue;
    }
    code = k2 | 8 * k1;
    switch ( code )
    {
      case 0: case 1: case 8: case 9: case 36: case 39: case 54:
        n = put(ways, n, max, 0xffffffffu, after, k2, code, 0, 0);
        break;
      case 6: case 14: case 38: case 62:
        n = put(ways, n, max, 0xffffffffu, after, k2, code, 1, 0);
        break;
      case 55: case 63:
        n = put(ways, n, max, 0xffffffffu, after, k2, code, (after & 0x1fffc) != (w1 & 0x1fffc) ? 2 : 0, 0);
        break;
      case 4:
        if ( !inv_decay_operand_readable((const void *)d2[2], 4) || *(const unsigned int *)d2[2] & 2 )
          break;   /* (the pointed word's bit 1 is clear after; the code writes through it, so it is a word) */
        {
          int before = n, k;
          n = through_set(ways, n, max, after, 0, k2, code, 0, 0);
          for ( k = before; k < n; ++k )
            ways[k].pointed_bit_any = 1;   /* (D2+8's word: bit 1 clear after, any before) */
        }
        break;
      case 7: case 12: case 15:
        n = through_set(ways, n, max, after, 0, k2, code, 1, 0);
        break;
      case 32:
        if ( after == 2 )
          n = put(ways, n, max, 0, 0, k2, code, 0, 0);
        break;
      case 48:
        {
          unsigned int expected = c1 && c1 <= 0x7fff ? (4 * c1 & 0x1fffc) | 2 : 0;
          if ( after == expected )
            n = put(ways, n, max, 0, 0, k2, code, 0, 0);
        }
        break;
      case 52: case 60:
        n = through_set(ways, n, max, after, (int)c1, k2, code, 0, 0);
        break;
      case 56: case 57:
        n = through_set(ways, n, max, after, (int)c1, k2, code, 0, 1);
        break;
      case 33: case 49:
        *unmodelled = 1;
        break;
      default:
        n = put(ways, n, max, 0xffffffffu, after, k2, code, 1, 0);
        break;
    }
  }
  return n;
}
