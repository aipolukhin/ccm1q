#include "compiler_abi.h"
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *pointer_type);
extern int __cdecl make_typed_constant(int value, const SdsTypeHeader *source_type);
int __cdecl make_member_offset_constant(int member_offset, SdsTypeHeader *source);

int __cdecl make_member_offset_constant(int member_offset, SdsTypeHeader *source)
{
  SdsTypeHeader pointer_type;

  make_pointer_type(source, &pointer_type);
  return make_typed_constant(member_offset, &pointer_type);
}
