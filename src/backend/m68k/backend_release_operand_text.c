/* Release saved operand text according to the ownership byte immediately before it. */
#include "compiler_abi.h"
extern void __cdecl lib_free(void *Block);
void __cdecl backend_release_operand_text(int text_address);

void __cdecl backend_release_operand_text(int text_address)
{
  unsigned char *stored_text = (unsigned char *)text_address - 1;
  if ( *stored_text == 2 )
    lib_free(stored_text);
  else
    *stored_text = 0;
}
