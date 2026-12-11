/* 0041a6ee. Release saved operand text according to the ownership byte immediately before it. */
#include "ccm1q_raw.h"
extern void __cdecl ccm1q_ref_00497a60(void *Block) __asm__("FUN_00497a60");
void __cdecl backend_release_operand_text(int text_address) __asm__("FUN_0041a6ee");

void __cdecl backend_release_operand_text(int text_address)
{
  unsigned char *stored_text = (unsigned char *)text_address - 1;
  if ( *stored_text == 2 )
    ccm1q_ref_00497a60(stored_text);
  else
    *stored_text = 0;
}
