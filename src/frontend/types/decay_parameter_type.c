#include "compiler_abi.h"
#include "symbol_kinds.h"

int copy_words8(unsigned int *, unsigned int *);
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
int decay_parameter_type(int symbol)
{
  int result;
  SdsTypeHeader source;
  SdsTypeHeader destination;
  int symbol_bytes;

  symbol_bytes = symbol;
  result = ((const SdsSymbol *)symbol)->record_class;
  if ( result == 104 )
  {
    result = symbol_bytes;
    if ( (((const SdsSymbol *)symbol_bytes)->flags & SDS_BASE_VIRTUAL) != 0 )
    {
      copy_words8(&source, (unsigned int *)(symbol_bytes + 24));
      make_pointer_type(&source, &destination);
      return copy_words8((unsigned int *)(symbol + 24), &destination);
    }
  }
  return result;
}
