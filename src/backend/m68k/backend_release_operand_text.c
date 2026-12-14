/* Release saved operand text according to the ownership byte immediately before it. */
#include "compiler_abi.h"
#include "m68k_selection.h"

void lib_free(void *Block);
void backend_release_operand_text(char *text)
{
  unsigned char *stored_text = (unsigned char *)text - 1;
  if ( *stored_text == 2 )
    lib_free(stored_text);
  else
    *stored_text = 0;
}
