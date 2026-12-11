/* 0048ae42 make_address_node (READ: make_unary_node(ADDRESS) typed make_pointer_type(operand)) */
#include "ccm1q_raw.h"
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
SdsNodeCandidate *__cdecl make_address_node(SdsTypeHeaderCandidate *source) __asm__("FUN_0048ae42");

SdsNodeCandidate *__cdecl make_address_node(SdsTypeHeaderCandidate *source)
{
  SdsTypeHeaderCandidate destination; // [esp+Ch] [ebp-8h] BYREF

  make_pointer_type(source, &destination);
  return make_unary_node(0x14u, (unsigned int)source, &destination);
}
