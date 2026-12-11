/* Inverse of layout_initializer_type (00449dc1), from its code: the type's base code
   (type_base_code); the constructor flag taken and cleared; a non-array, or an array of
   known bound (ccm_header_mode_word), placed at the initializer offset (allocate_member_offset
   of the offset, mode 5; the offset then its value); an array initialized
   (initialize_array: its open bound the value), a struct (initialize_struct; the dialect's
   constructed aggregates refused), else a scalar (initialize_scalar); the offset the
   allocation's count after (else as before).  So the trace, the offset before and after,
   the constructor flag after and the value are a member when the code run on them gives
   them (inv_layout_initializer_type_member: 1, or 0; -1 the dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_lit __asm__("DAT_004be690");

int inv_layout_initializer_type_member(unsigned int type_header, int offset_before, int offset_after, int constructor_after, int value, const InvDriverCall *calls,
                                       int count)
{
  int k = 0, base, offset = offset_before, got = 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_BASE_CODE || calls[k].a != type_header )
    return 0;
  base = (int)calls[k++].value;
  if ( base == 768 )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_MODE_WORD || calls[k].a != type_header )
      return 0;
  }
  if ( base != 768 || calls[k++].value )
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_ALLOCATE_OFFSET || calls[k].b != type_header || calls[k].c != 5 || calls[k].d || calls[k].e != (unsigned int)offset_before )
      return 0;
    offset = (int)calls[k++].out;
  }
  if ( base == 10 && dialect_lit )
    return -1;   /* (the dialect's constructed aggregates) */
  if ( k >= count || calls[k].kind != (base == 768 ? INV_DRIVER_INITIALIZE_ARRAY : base == 10 ? INV_DRIVER_INITIALIZE_STRUCT : INV_DRIVER_INITIALIZE_SCALAR)
       || calls[k].a != type_header )
    return 0;
  if ( base == 768 )
    got = (int)calls[k].value;
  ++k;
  return k == count && offset_after == offset && !constructor_after && value == got;
}
