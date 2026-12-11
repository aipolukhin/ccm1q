/* 004553f3 make_member_offset_constant (READ: make_typed_constant(offset, pointer to the member type): 0043e553's member access offset) */
#include "ccm1q_raw.h"
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *pointer_type) __asm__("FUN_00486adc");
extern int __cdecl make_typed_constant(int value, const SdsTypeHeaderCandidate *source_type) __asm__("FUN_004553a0");
int __cdecl make_member_offset_constant(int member_offset, SdsTypeHeaderCandidate *source) __asm__("FUN_004553f3");

int __cdecl make_member_offset_constant(int member_offset, SdsTypeHeaderCandidate *source)
{
  SdsTypeHeaderCandidate pointer_type; // [esp+Ch] [ebp-8h] BYREF

  make_pointer_type(source, &pointer_type);
  return make_typed_constant(member_offset, &pointer_type);
}
