/* Read the function descriptor payload from the current derivation entry. */
#include "compiler_abi.h"
unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);

unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header)
{
  return type_header->derivation_table[type_header->derivation_index].polymorphic_payload;
}
