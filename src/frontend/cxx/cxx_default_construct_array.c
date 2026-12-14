/* Invokes the vector constructor path without an existing argument tree. */
#include "compiler_abi.h"
#include "cxx_record_types.h"

SdsExpression *cxx_default_construct_array(SdsExpression *destination_object, SdsTypeHeader *array_type,
                                           int construction_mode)
{
  return cxx_build_vector_constructor(destination_object, array_type, construction_mode, 0);
}
