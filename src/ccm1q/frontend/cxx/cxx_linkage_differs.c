/* Compares the declaration linkage byte with the current linkage, with the original exception for function declarations carrying flag 0x40. */
#include "compiler_abi.h"
extern signed char current_storage_class;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
int __cdecl cxx_linkage_differs(SdsSymbol *symbol);

int __cdecl cxx_linkage_differs(SdsSymbol *symbol)
{
  const signed char declared_linkage = symbol->declared_linkage;
  return declared_linkage != current_storage_class
      && current_storage_class != 1
      && (declared_linkage != 1 || ((symbol->flags & 0x40) != 0
                                   && header_is_function(&symbol->type_header)));
}
