#include "compiler_abi.h"

int backend_type_size_bytes(SdsTypeHeader *type_header);
SdsTypeHeader *integer_type_of_size(int object_size, int signed_requested);
SdsTypeHeader *integer_type_like(SdsTypeHeader *type_header, int signed_requested)
{
  int object_size;

  object_size = backend_type_size_bytes(type_header);
  return integer_type_of_size(object_size, signed_requested);
}
