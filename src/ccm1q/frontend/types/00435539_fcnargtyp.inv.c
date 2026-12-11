/* Inverse of fcnargtyp (00435539), from its code: the two types' function descriptors
   (ccm_function_descriptor; none is the fatal "no barg"); the case the second's class
   (descriptor_class_code of its word +4) with eight times the first's: the value the first
   or the second type by the case; case 7 clears the second's flag 2 and sets its count 0
   (ccm_set_descriptor_count); 33 sets the second's flag 2 and its count to its parameters'
   bytes (parameter_bytes), 49 checks those bytes against the first's count (a mismatch: the
   message, -1) and sets flag 2 and the first's count; 55 and 63 report a count mismatch only (the message); 6, 14, 38, 62 and the others are
   fatal (-1).  So the trace (set_descriptor_count's record with the word before it) gives
   the second's word before (that word with flag 2 again for case 7), the case and the
   value; the descriptors are the trace's first two records (the accessor's), then
   set_descriptor_count's (inv_fcnargtyp_member: 1, or 0; -1 the trap and fatal cases). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_fcnargtyp_member(const InvType *first, const InvType *second, const InvType *value, const InvDriverCall *calls, int count)
{
  const unsigned int *d1, *d2;
  unsigned int w1, w2, set_count = 0;
  int code1, code2, b0, b1, none, which, bytes = -1;
  if ( count < 2 || calls[0].kind != INV_DRIVER_DESCRIPTOR || calls[0].a != (unsigned int)first || calls[1].kind != INV_DRIVER_DESCRIPTOR
       || calls[1].a != (unsigned int)second )
    return 0;
  d1 = (const unsigned int *)calls[0].value, d2 = (const unsigned int *)calls[1].value;
  if ( !d1 || !d2 )
    return -1;
  w1 = d1[1], w2 = d2[1];
  calls += 2, count -= 2;
  if ( count && calls[0].kind == INV_DRIVER_PARAMETER_BYTES )   /* (33, 49: the bytes, then the count with flag 2 set before it) */
  {
    if ( count != 2 || calls[0].a != (unsigned int)d2 || calls[1].kind != INV_DRIVER_SET_COUNT || calls[1].a != (unsigned int)d2 || !(calls[1].c & 2) )
      return 0;
    bytes = (int)calls[0].value, set_count = calls[1].b, w2 = calls[1].c & ~2u, count = 0;
  }
  else if ( count == 1 && calls[0].kind == INV_DRIVER_SET_COUNT && calls[0].a == (unsigned int)d2 )
    w2 = calls[0].c | 2;   /* (case 7: the word before the count, flag 2 cleared before it) */
  else if ( count )
    return 0;
  code1 = (int)(w1 & 1) + 4 * (int)((w1 & 2) >> 1) - 2 * !(w1 & 0x1fffc) + 2;
  code2 = (int)(w2 & 1) + 4 * (int)((w2 & 2) >> 1) - 2 * !(w2 & 0x1fffc) + 2;
  if ( !inv_descriptor_class_code(code1, &b0, &b1, &none) || !inv_descriptor_class_code(code2, &b0, &b1, &none) )
    return 0;
  switch ( code2 | 8 * code1 )
  {
    case 0: case 4: case 8: case 12: case 15: case 32: case 36: case 48: case 52: case 54: case 56: case 57: case 60:
      which = 1;
      break;
    case 1: case 9: case 39: case 55: case 63:
      which = 2;
      break;
    case 7:
      which = 2;
      if ( count != 1 || calls[0].b != 0 )
        return 0;
      return value == second;
    case 33:
      return bytes >= 0 && set_count == (unsigned int)bytes && value == second;
    case 49:
      if ( bytes < 0 )
        return 0;
      if ( (unsigned int)bytes != (w1 & 0x1fffc) >> 2 )
        return -1;   /* (the count mismatch message) */
      return set_count == (w1 & 0x1fffc) >> 2 && value == second;
    default:
      return -1;   /* (the fatal template errors) */
  }
  return count == 0 && bytes < 0 && value == (which == 1 ? first : second);
}
