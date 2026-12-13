#include "compiler_abi.h"
extern unsigned int __cdecl make_symbol_reference(int, int, int);
extern unsigned int __cdecl make_indirection(int);
int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset);

int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset)
{
  int reference;

  reference = make_symbol_reference(symbol, reference_type, reference_offset);
  return make_indirection(reference);
}
