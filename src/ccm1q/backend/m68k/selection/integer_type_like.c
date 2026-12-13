#include "compiler_abi.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsTypeHeader *__cdecl integer_type_of_size(int object_size, int signed_requested);
SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested);

SdsTypeHeader *__cdecl integer_type_like(SdsTypeHeader *type_header, int signed_requested)
{
  int object_size;

  object_size = backend_type_size_bytes(type_header);
  return integer_type_of_size(object_size, signed_requested);
}
