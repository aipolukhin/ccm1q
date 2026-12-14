/* Return the encoded word in a type derivation. */
#include "compiler_abi.h"
#include "type_queries.h"

unsigned int type_derivation_word(const SdsTypeHeader *type_header)
{
  return current_type_derivation(type_header)->polymorphic_payload;
}
