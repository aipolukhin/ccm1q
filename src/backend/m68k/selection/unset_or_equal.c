#include "compiler_abi.h"
#include "type_queries.h"

int unset_or_equal(const SdsTypeDescriptor *left, const SdsTypeDescriptor *right)
{
  return !left || !right || right == left;
}
