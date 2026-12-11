/* Inverse of opcode_present_callback (00420d15), from its code: a node of the wanted
   opcode sets opcode_present; other nodes leave it.  So a node of the opcode leaves the
   flag 1, before any (2); another leaves it as it was (1); 0 when not one the call
   leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int opcode_present_inverse __asm__("DAT_004b74bc");
extern signed char wanted_opcode_inverse __asm__("DAT_004b74c0");

int inv_opcode_present_callback(const InvNode *node)
{
  if ( (signed char)node->opcode_0a == wanted_opcode_inverse )
    return opcode_present_inverse == 1 ? 2 : 0;
  return 1;
}
