/* 0047fa02 cxx_make_thunk_parameter_table (READ: IDA. Builds a synthesized method parameter list and derivation descriptor, including the reserved this and that names.) */
#include "ccm1q_raw.h"
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *parameter_type) __asm__("FUN_00486adc");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_thunk_this_parameter[] __asm__("DAT_004ae948");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern char str_dtor[] __asm__("s_:dtor_004a3fc0");
extern char str_thunk_that_parameter[] __asm__("DAT_004ae950");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int __cdecl cxx_encode_formal_byte_count(int) __asm__("FUN_004885fc");
SdsDerivationEntryCandidate *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeaderCandidate *type_header, int thunk_kind, __int16 derivation_size) __asm__("FUN_0047fa02");

SdsDerivationEntryCandidate *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeaderCandidate *type_header, int thunk_kind, __int16 derivation_size)
{
  unsigned int class_referent;
  int formal_list_flags;
  SdsDerivationEntryCandidate *formals_derivation;
  int byte_count;
  SdsTypeHeaderCandidate parameter_type;
  int formal_list;
  int parameter_symbol;

  make_pointer_type(type_header, &parameter_type);
  byte_count = 0;
  push_numbered_scope();
  ccm_create_internal_symbol(&formal_list, nullptr, 114, 0);
  ccm_create_internal_symbol(&parameter_symbol, str_thunk_this_parameter, 96, 0);
  *(_DWORD *)(parameter_symbol + 8) |= 0x200u;
  copy_words8((_DWORD *)(parameter_symbol + 24), (const _DWORD *)&parameter_type);
  allocate_member_offset(&byte_count, &parameter_type, 3, nullptr);
  if ( thunk_kind == 2 )
  {
    ccm_create_internal_symbol(&parameter_symbol, str_dtor, 96, 0);
    *(_DWORD *)(parameter_symbol + 8) |= 0x200u;
    parameter_type.kind_qualifiers = 4;
    parameter_type.derivation_count = 0;
    copy_words8((_DWORD *)(parameter_symbol + 24), (const _DWORD *)&parameter_type);
    allocate_member_offset(&byte_count, &parameter_type, 3, nullptr);
  }
  else if ( thunk_kind == 3 || thunk_kind == 4 )
  {
    ccm_create_internal_symbol(&parameter_symbol, str_thunk_that_parameter, 96, 0);
    *(_DWORD *)(parameter_symbol + 8) |= 0x200u;
    allocate_derivation_table((int *)&parameter_type.derivation_table, 2);
    parameter_type.kind_qualifiers = type_header->kind_qualifiers;
    parameter_type.derivation_count = 1;
    parameter_type.derivation_index = 0;
    set_derivation((int)&parameter_type, 0, 8, 0);
    class_referent = ccm_function_descriptor(type_header);
    set_derivation_at((int)&parameter_type, 1, 0, class_referent);
    copy_words8((_DWORD *)(parameter_symbol + 24), (const _DWORD *)&parameter_type);
    allocate_member_offset(&byte_count, &parameter_type, 3, nullptr);
  }
  ccm_create_internal_symbol(&parameter_symbol, nullptr, 115, 0);
  advance_counter();
  formal_list_flags = cxx_encode_formal_byte_count(byte_count);
  *(_DWORD *)(formal_list + 4) = formal_list_flags;
  allocate_derivation_table((int *)&formals_derivation, derivation_size);
  formals_derivation->kind_or_flags = 2;
  formals_derivation->polymorphic_payload = formal_list;
  return formals_derivation;
}
