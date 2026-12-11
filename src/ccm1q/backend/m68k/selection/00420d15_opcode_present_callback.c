/* 00420d15 opcode_present_callback (READ: the flag set for a node of the wanted opcode) */
#include "ccm1q_raw.h"
extern int opcode_present __asm__("DAT_004b74bc");
extern char wanted_opcode __asm__("DAT_004b74c0");
void __cdecl opcode_present_callback(SdsNodeCandidate *node) __asm__("FUN_00420d15");

void __cdecl opcode_present_callback(SdsNodeCandidate *node)
{
  if ( (char)node->opcode == wanted_opcode )
    opcode_present = 1;
}
