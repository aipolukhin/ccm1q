#include "compiler_abi.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
int __cdecl decay_parameter_type(int symbol);

int __cdecl decay_parameter_type(int symbol)
{
  int result;
  SdsTypeHeader source;
  SdsTypeHeader destination;
  int symbol_bytes;

  symbol_bytes = symbol;
  result = *(char *)(symbol + 20);
  if ( result == 104 )
  {
    result = symbol_bytes;
    if ( (*(unsigned char *)(symbol_bytes + 11) & 2) != 0 )
    {
      copy_words8(&source, (unsigned int *)(symbol_bytes + 24));
      make_pointer_type(&source, &destination);
      return copy_words8((unsigned int *)(symbol + 24), &destination);
    }
  }
  return result;
}
