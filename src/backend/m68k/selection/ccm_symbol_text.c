/* Mark a symbol as referenced and return its recorded name or generated label. */
#include "compiler_abi.h"

unsigned int gensym_stmt(unsigned int);
unsigned char *gensym(unsigned int);
unsigned char *ccm_symbol_text(int symbol_address)
{
  *(unsigned int *)(symbol_address + 8) |= 2u;
  if ( !*(unsigned int *)(symbol_address + 12) )
    return (unsigned char *)(symbol_address + 48);
  if ( (*(unsigned char *)(symbol_address + 8) & 4) != 0 )
    return (unsigned char *)gensym_stmt(*(unsigned int *)(symbol_address + 12));
  return gensym(*(unsigned int *)(symbol_address + 12));
}
