/* Invokes the vector constructor path without an existing argument tree. */
#include "compiler_abi.h"
extern unsigned int __cdecl cxx_build_vector_constructor(int, SdsTypeHeader *type_header, int, unsigned int);
int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeader *array_type, int construction_mode);

int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeader *array_type, int construction_mode)
{
  return cxx_build_vector_constructor(destination_object, array_type, construction_mode, 0);
}
