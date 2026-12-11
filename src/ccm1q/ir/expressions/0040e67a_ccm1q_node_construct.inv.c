/* Inverse of ccm1q_node_construct (0040e67a), from its code: the opcode selects its
   constructor (49/50, 72, 73, 74, 75 with 0, 80, 81/82, 83-85, 86-91; the opcode passed to
   those of several), the value its; another opcode the "bother" internal error, which exits
   (-1).  So the trace (the constructor's pre-order record: its address and arguments) gives
   the opcode and the operands (inv_ccm1q_node_construct_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ccm1q_node_construct_member(int opcode, unsigned int first, unsigned int second, unsigned int value, const InvDriverCall *calls, int count)
{
  unsigned int constructor, a = (unsigned int)opcode, b = first, c = second;
  switch ( opcode )
  {
  case 49: case 50: constructor = 0x40d010; break;
  case 72: constructor = 0x40d422, a = first, b = second, c = 0; break;
  case 73: constructor = 0x40ed6a, a = first, b = second, c = 0; break;
  case 74: constructor = 0x40d7ed, a = first, b = second, c = 0; break;
  case 75: constructor = 0x40e7e7, a = first, b = second, c = 0; break;
  case 80: constructor = 0x40eafb, a = first, b = second, c = 0; break;
  case 81: case 82: constructor = 0x40d1b4; break;
  case 83: case 84: case 85: constructor = 0x40d0f4; break;
  case 86: case 87: case 88: case 89: case 90: case 91: constructor = 0x40dc5e; break;
  default: return -1;
  }
  return count == 1 && calls[0].kind == INV_DRIVER_CONSTRUCT && calls[0].a == constructor && calls[0].b == a && calls[0].c == b && calls[0].d == c
         && calls[0].value == value;
}
