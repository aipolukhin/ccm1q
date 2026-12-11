/* Inverse of frame_off (00455426), from its code: frame_pointer_mode 1 or 2 copies the stack
   pointer node, 3 the frame pointer node (backend_copy_expression_node); the member offset
   constant of the offset and its type (make_member_offset_constant), marked 8 in the stack
   modes, is added to it (ccm1q_construct_72), the value the sum; another mode the
   "frame_off" internal error, which exits (-1).  So the trace (the copy's and the
   constant's records, the sum's pre-order record with the constant's flags at its entry)
   gives the offset and its type (inv_frame_off_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char frame_pointer_mode_off __asm__("DAT_004bd6a1");
extern unsigned char stack_pointer_node_off[48] __asm__("DAT_004bc720");
extern unsigned char frame_pointer_node_off[48] __asm__("DAT_004bc7a0");
int inv_frame_off_member(unsigned int member_offset, unsigned int offset_type, unsigned int value, const InvDriverCall *calls, int count)
{
  int stack_mode = frame_pointer_mode_off == 1 || frame_pointer_mode_off == 2;
  if ( !stack_mode && frame_pointer_mode_off != 3 )
    return -1;
  return count == 3 && calls[0].kind == INV_DRIVER_COPY_NODE && calls[0].a == (unsigned int)(stack_mode ? stack_pointer_node_off : frame_pointer_node_off)
         && calls[1].kind == INV_DRIVER_MEMBER_OFFSET && calls[1].a == member_offset && calls[1].b == offset_type && calls[2].kind == INV_DRIVER_CONSTRUCT
         && calls[2].a == 0x40d422 && calls[2].b == calls[0].value && calls[2].c == calls[1].value && !calls[2].d && (!stack_mode || (calls[2].e & 8))
         && calls[2].value == value;
}
