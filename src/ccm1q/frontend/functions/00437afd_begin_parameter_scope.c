/* 00437afd begin_parameter_scope (READ: a numbered scope pushed, internal start (114) and end (115) symbols made (C++: this, ctor/dtor), the start symbol +4 the stack mode with bit 31 and both flagged 8) */
#include "ccm1q_raw.h"
extern int push_numbered_scope(void) __asm__("FUN_0047b2a5");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a604c[] __asm__("DAT_004a604c");
extern _DWORD __cdecl make_tagged_type(SdsTypeHeaderCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0045528d");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern char str_dtor[] __asm__("s_:dtor_004a3fc0");
extern char str_ctor[] __asm__("s_:ctor_004a3fb8");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
extern int advance_counter(void) __asm__("FUN_0047b2c6");
extern int stack_top_mode(void) __asm__("FUN_004549f5");
extern char opt_50_dialect __asm__("DAT_004be690");
int __cdecl begin_parameter_scope(SdsNominalRecordCandidate *owner_class) __asm__("FUN_00437afd");

int __cdecl begin_parameter_scope(SdsNominalRecordCandidate *owner_class)
{
  int byte_count; // [esp+Ch] [ebp-18h] BYREF
  unsigned int parameter_flags; // [esp+10h] [ebp-14h]
  SdsTypeHeaderCandidate type_header; // [esp+14h] [ebp-10h] BYREF
  int scope_start; // [esp+1Ch] [ebp-8h] BYREF
  int parameter_or_scope_end; // [esp+20h] [ebp-4h] BYREF

  byte_count = 0;
  push_numbered_scope();
  ccm_create_internal_symbol(&scope_start, nullptr, 114, 0);
  if ( owner_class )
  {
    ccm_create_internal_symbol(&parameter_or_scope_end, ccm1q_ref_004a604c, 96, 0);
    *(_DWORD *)(parameter_or_scope_end + 8) |= 0x200u;
    make_tagged_type(&type_header, owner_class);
    type_header.derivation_count = 1;
    type_header.derivation_index = -5;
    copy_words8((_DWORD *)(parameter_or_scope_end + 24), &type_header);
    allocate_member_offset(&byte_count, &type_header, 3, nullptr);
    if ( !lib_strcmp(&identifier_text, owner_class->name_prefix_30) && (cxx_lookup_pending || cxx_has_virtual_base(owner_class)) )
    {
      ccm_create_internal_symbol(&parameter_or_scope_end, &str_dtor[(str_ctor - str_dtor) & ((cxx_lookup_pending != 0) - 1)], 96, 0);
      *(_DWORD *)(parameter_or_scope_end + 8) |= 0x200u;
      type_header.kind_qualifiers = 4;
      type_header.derivation_count = 0;
      copy_words8((_DWORD *)(parameter_or_scope_end + 24), &type_header);
      allocate_member_offset(&byte_count, &type_header, 3, nullptr);
    }
  }
  ccm_create_internal_symbol(&parameter_or_scope_end, nullptr, 115, 0);
  advance_counter();
  if ( stack_top_mode() )
    parameter_flags = 2;
  else
    parameter_flags = 0;
  if ( opt_50_dialect )
  {
    if ( parameter_flags )
    {
      if ( byte_count )
        parameter_flags = parameter_flags & 0xFFFE0003 | (4 * byte_count) & 0x1FFFC;
      else
        parameter_flags = 0;
    }
    parameter_flags |= 1u;
  }
  else
  {
    *(_DWORD *)(parameter_or_scope_end + 8) |= 8u;
    *(_DWORD *)(scope_start + 8) |= 8u;
    parameter_flags |= 0x80000000;
  }
  *(_DWORD *)(scope_start + 4) = parameter_flags;
  return scope_start;
}
