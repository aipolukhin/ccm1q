/* Inverse of backend_type_class (00486135), from its code: by type_base_code — 512 gives
   12, 768 31; 256 gives 19 with derivation kind bit 0x10, else by the size in bytes and a
   depth-1 function kind 21/20 (size 4 / not) or 11/10; 1 gives 1; 2..5 by the type width
   and 9 by the size in bytes, unsigned 7/5/3, signed 6/4/2 (4 / 2 / other); 6..8 by the
   width 8 (4) or 9; 10 gives 19; 11 by the mode word's low byte unsigned 18/17/16, signed
   15/14/13; other codes are an internal error.  So a class gives the ways that lead to
   it: their number (each a base code with its conditions). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short type_widths_class[16] __asm__("DAT_004bdb80");

static int way(InvTypeClassWay *w, int base_code, int unsigned_bit, int measure, int size_rule, int kind16, int function_pointer)
{
  w->base_code = base_code, w->unsigned_bit = unsigned_bit, w->measure = measure, w->size_rule = size_rule;
  w->kind16 = kind16, w->function_pointer = function_pointer;
  return 1;
}

/* the size rule of a result among (4, 2, other) */
static int rule_of(int code, int four, int two, int other)
{
  return code == four ? 4 : code == two ? 2 : code == other ? 0 : -2;
}

int inv_backend_type_class(int type_class, InvTypeClassWay *ways)
{
  int n = 0, b, rule;
  switch ( type_class )
  {
    case 12: return way(&ways[0], 512, -1, 0, -1, -1, -1);
    case 31: return way(&ways[0], 768, -1, 0, -1, -1, -1);
    case 1: return way(&ways[0], 1, -1, 0, -1, -1, -1);
    case 19:
      n += way(&ways[n], 256, -1, 0, -1, 1, -1);
      n += way(&ways[n], 10, -1, 0, -1, -1, -1);
      return n;
    case 21: case 20: case 11: case 10:
      return way(&ways[0], 256, -1, 2, type_class == 21 || type_class == 11 ? 4 : 1, 0, type_class == 21 || type_class == 20);
    case 8: case 9:
      for ( b = 6; b <= 8; ++b )
        if ( (type_widths_class[b] == 4) == (type_class == 8) )
          n += way(&ways[n], b, -1, 0, -1, -1, -1);
      return n;
  }
  /* the integers 2..7 and the bit fields 13..18 */
  if ( (rule = rule_of(type_class, 7, 5, 3)) != -2 || (rule = rule_of(type_class, 6, 4, 2)) != -2 )
  {
    int is_unsigned = type_class == 7 || type_class == 5 || type_class == 3;
    for ( b = 2; b <= 5; ++b )
    {
      int w = type_widths_class[b], r = w == 4 ? 4 : w == 2 ? 2 : 0;
      if ( r == rule )
        n += way(&ways[n], b, is_unsigned ? 0x20 : 0, 1, rule, -1, -1);
    }
    n += way(&ways[n], 9, is_unsigned ? 0x20 : 0, 2, rule, -1, -1);
    return n;
  }
  if ( (rule = rule_of(type_class, 18, 17, 16)) != -2 || (rule = rule_of(type_class, 15, 14, 13)) != -2 )
    return way(&ways[0], 11, type_class >= 16 ? 0x20 : 0, 3, rule, -1, -1);
  return 0;
}
