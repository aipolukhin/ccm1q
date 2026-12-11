/* Inverse of make_symbol_reference (0043e392), from its code: the type's function and const
   tests (header_is_function, ccm_qualifier_test 0x40 / 1), the const bit cleared when asked;
   then with third_frame_used a non-const non-function symbol is the base register node's
   copy plus the symbol node (make_symbol_node, backend_copy_expression_node,
   ccm1q_construct_72), with second_frame_used a const one the second frame base node's copy
   plus it, another the symbol node itself with opcode 13 (opt_1a functions, opt_1b consts,
   opt_66 the rest) or 12.  So the trace (the tests, the node, the copy, the sum's pre-order
   record), the type after and the node give the arguments; the const bit before a clear is
   lost: either (inv_make_symbol_reference_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char third_frame_used_reference __asm__("DAT_004a2794");
extern char second_frame_used_reference __asm__("DAT_004a2798");
extern char opt_1a_reference __asm__("DAT_004be65a");
extern char opt_1b_reference __asm__("DAT_004be65b");
extern char opt_66_reference __asm__("DAT_004be6a6");
extern unsigned char base_register_node_reference[48] __asm__("DAT_004bc750");
extern unsigned char second_frame_base_node_reference[48] __asm__("DAT_004bc7e0");
int inv_make_symbol_reference_member(unsigned int symbol, const unsigned char *type_header, int clear_const, const unsigned char *value,
                                     const InvDriverCall *calls, int count)
{
  const unsigned char *base = 0;
  unsigned int is_function, is_const;
  if ( count < 3 || calls[0].kind != INV_DRIVER_IS_FUNCTION || calls[0].a != (unsigned int)type_header || calls[1].kind != INV_DRIVER_QUALIFIER
       || calls[1].a != (unsigned int)type_header || calls[1].b != 0x40 || calls[1].c != 1 || (clear_const && (type_header[0] & 0x40)) )
    return 0;
  is_function = calls[0].value, is_const = calls[1].value;
  if ( calls[2].kind != INV_DRIVER_SYMBOL_NODE || calls[2].a != symbol || calls[2].b != (unsigned int)type_header )
    return 0;
  if ( third_frame_used_reference && !is_const && !is_function )
    base = base_register_node_reference;
  else if ( second_frame_used_reference && is_const )
    base = second_frame_base_node_reference;
  if ( !base )
    return count == 3 && calls[2].value == (unsigned int)value
           && value[10] == ((opt_1a_reference && is_function) || (opt_1b_reference && is_const) || (opt_66_reference && !is_const && !is_function) ? 13 : 12);
  return count == 5 && calls[3].kind == INV_DRIVER_COPY_NODE && calls[3].a == (unsigned int)base && calls[4].kind == INV_DRIVER_CONSTRUCT
         && calls[4].a == 0x40d422 && calls[4].b == calls[3].value && calls[4].c == calls[2].value && !calls[4].d && calls[4].value == (unsigned int)value;
}
