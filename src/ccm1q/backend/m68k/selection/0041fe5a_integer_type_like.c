/* 0041fe5a integer_type_like (READ: integer_type_of_size(backend_type_size_bytes(type), signed)) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern SdsTypeHeaderCandidate *__cdecl integer_type_of_size(int object_size, int signed_requested) __asm__("FUN_00486cdc");
SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");

SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested)
{
  int object_size; // eax

  object_size = backend_type_size_bytes(type_header);
  return integer_type_of_size(object_size, signed_requested);
}
