/* 0042783e cxx_default_construct_array (READ: IDA. Invokes the vector constructor path without an existing argument tree.) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl cxx_build_vector_constructor(int, SdsTypeHeaderCandidate *type_header, int, _DWORD) __asm__("FUN_00427864");
int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeaderCandidate *array_type, int construction_mode) __asm__("FUN_0042783e");

int __cdecl cxx_default_construct_array(int destination_object, SdsTypeHeaderCandidate *array_type, int construction_mode)
{
  return cxx_build_vector_constructor(destination_object, array_type, construction_mode, 0);
}
