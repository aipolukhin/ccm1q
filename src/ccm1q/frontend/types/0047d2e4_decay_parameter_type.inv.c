/* Inverse of decay_parameter_type (0047d2e4), from its code: a symbol of class 104 (+0x14)
   with flag 2 (+0x0b) gets its type (+0x18) copied out, made the pointer to it
   (make_pointer_type) and copied back, the value copy_words8's (the type's second word);
   another class gives the class, flag 2 clear the symbol.  So the trace (the one
   make_pointer_type when so) and the value tell the path; then the type now is a pointer
   type whose pointee family (make_pointer_type's inverse) holds the type before
   (inv_decay_parameter_type: 1 and that family in *source when decayed, 2 when not, 0
   not a member). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_decay_parameter_type(const unsigned char *symbol, int value, const InvDriverCall *calls, int count, InvPointerTypeSource *source)
{
  int kind = (signed char)symbol[20];
  if ( kind != 104 )
    return !count && value == kind ? 2 : 0;
  if ( !(symbol[11] & 2) )
    return !count && value == (int)symbol ? 2 : 0;
  if ( count != 1 || calls[0].kind != INV_DRIVER_MAKE_POINTER || !inv_make_pointer_type((const InvType *)(symbol + 24), source) )
    return 0;
  return value == ((const int *)(symbol + 24))[1];
}
