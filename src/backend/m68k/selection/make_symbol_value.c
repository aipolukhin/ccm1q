#include "compiler_abi.h"

unsigned int make_symbol_reference(int, int, int);
unsigned int make_indirection(int);
int make_symbol_value(int symbol, int reference_type, int reference_offset)
{
  int reference;

  reference = make_symbol_reference(symbol, reference_type, reference_offset);
  return make_indirection(reference);
}
