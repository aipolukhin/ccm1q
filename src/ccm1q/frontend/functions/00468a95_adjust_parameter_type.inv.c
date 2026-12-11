/* Inverse of adjust_parameter_type (00468a95), from its code: a void type (header_is_void,
   its record) the error message (ccm_raw_template_message: a trap here, -1); then by its derivation kind (ccm_derivation_kind): a function (2) the
   header made a pointer to it (make_pointer_type into a copy, copied back), an array (3)
   its derivations made its own (copy_type_derivations of a copy) and entry 0 a pointer
   (set_derivation 4, payload 0); the value the dialect byte (C++, opt_50: 0042fda1, a trap
   stub here: -1).  So the header before (8 bytes) and the trace of those calls are a
   member when the calls are the rule's and the header now its: the function case a pointer whose source (make_pointer_type's inverse)
   is the header before (inv_adjust_parameter_type_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_parameter __asm__("DAT_004be690");
int inv_adjust_parameter_type_member(const InvType *header, const InvType *before, int value, const InvDriverCall *calls, int count)
{
  int kind;
  if ( opt_50_parameter )
    return -1;
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_VOID || calls[0].a != (unsigned int)header )
    return 0;
  if ( calls[0].value )
    return -1;   /* (invalid void parameter: a trap) */
  ++calls, --count;
  if ( value || count < 1 || calls[0].kind != INV_DRIVER_DERIVATION_KIND0 || calls[0].a != (unsigned int)header )
    return 0;
  kind = (int)calls[0].value;
  if ( kind == 2 )
  {
    InvPointerTypeSource source;
    return count == 2 && calls[1].kind == INV_DRIVER_MAKE_POINTER && calls[1].a == (unsigned int)header && inv_make_pointer_type(header, &source)
           && inv_make_pointer_type_source_holds(&source, before);
  }
  if ( kind == 3 )
    return count == 3 && calls[1].kind == INV_DRIVER_COPY_DERIVATIONS && calls[1].b == (unsigned int)header && calls[1].c == 0
           && calls[2].kind == INV_DRIVER_SET_DERIVATION && calls[2].a == (unsigned int)header && calls[2].b == 0 && calls[2].c == 4 && calls[2].d == 0;
  return count == 1 && !memcmp(header, before, sizeof(*before));
}
