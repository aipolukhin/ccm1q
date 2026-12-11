/* 0048656a sizeof_units (READ: a type's size in units (functions 0, arrays by mode word, derivations by pointer kind, basic kinds by width)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl member_function_pointer_bytes(const SdsTypeDescriptorCandidate *function_member_owner) __asm__("FUN_0045bce1");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern int __cdecl member_pointer_bytes(SdsTypeDescriptorCandidate *function_member_owner) __asm__("FUN_0045bc99");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");

int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header)
{
  int derivation_kind; // [esp+14h] [ebp-10h]
  int pointer_units; // [esp+18h] [ebp-Ch]
  SdsTypeDescriptorCandidate *function_member_owner; // [esp+1Ch] [ebp-8h]
  SdsTypeDescriptorCandidate *data_member_owner; // [esp+1Ch] [ebp-8h]
  int base_kind; // [esp+20h] [ebp-4h]

  derivation_kind = ccm_derivation_kind(type_header);
  if ( derivation_kind )
  {
    if ( derivation_kind == 2 )
    {
      return 0;
    }
    else if ( derivation_kind == 3 )
    {
      return ccm_header_mode_word(type_header);
    }
    else
    {
      if ( derivation_kind_at(type_header, 1) == 2 )
      {
        pointer_units = ptrf_option;
        if ( (derivation_kind & 0x10) != 0 )
        {
          function_member_owner = struct_descriptor(type_header);
          return member_function_pointer_bytes(function_member_owner);
        }
      }
      else
      {
        pointer_units = ccm_internal_object_unit;
        if ( (derivation_kind & 0x10) != 0 )
        {
          data_member_owner = struct_descriptor(type_header);
          return member_pointer_bytes(data_member_owner);
        }
      }
      return pointer_units;
    }
  }
  else
  {
    base_kind = type_header->kind_qualifiers & 0xF;
    if ( ccm_type_widths[base_kind] < 0 )
    {
      if ( base_kind == 11 )
        return (unsigned __int16)ccm_header_mode_word(type_header) >> 8;
      else
        return complete_struct_descriptor(type_header)->size_04;
    }
    else
    {
      return ccm_type_widths[base_kind];
    }
  }
}
