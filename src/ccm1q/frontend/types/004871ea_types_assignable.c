/* 004871ea types_assignable (READ: assignment compatibility of two types (make_assignment's struct case)) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern void __cdecl fcnargmrg(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *a2) __asm__("FUN_00434985");
extern _DWORD __cdecl parameters_assignable(SdsNominalRecordCandidate *cursor, SdsNominalRecordCandidate *start, int) __asm__("FUN_00487704");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern _DWORD __cdecl unset_or_equal(SdsTypeDescriptorCandidate *, SdsTypeDescriptorCandidate *) __asm__("FUN_004876c8");
int __cdecl types_assignable(_DWORD *target_header, _DWORD *source_header, int mode) __asm__("FUN_004871ea");

int __cdecl types_assignable(_DWORD *target_header, _DWORD *source_header, int mode)
{
  int result; // eax
  SdsTypeDescriptorCandidate *source_member_owner; // ebx
  unsigned int source_array_extent; // ebx
  SdsNominalRecordCandidate *target_parameters; // eax
  SdsTypeDescriptorCandidate *target_descriptor; // eax
  unsigned int source_bit_field_mode; // ebx
  SdsNominalRecordCandidate *source_parameters; // [esp-8h] [ebp-40h]
  SdsTypeDescriptorCandidate *source_descriptor; // [esp-4h] [ebp-3Ch]
  int kind_case; // [esp+10h] [ebp-28h]
  SdsTypeHeaderCandidate source; // [esp+14h] [ebp-24h] BYREF
  SdsTypeHeaderCandidate type_header; // [esp+1Ch] [ebp-1Ch] BYREF
  int source_kind; // [esp+24h] [ebp-14h]
  int target_kind; // [esp+28h] [ebp-10h]
  int level_difference; // [esp+2Ch] [ebp-Ch]
  int pointer_level; // [esp+30h] [ebp-8h]
  int kind_mask; // [esp+34h] [ebp-4h]

  copy_words8(&type_header, target_header);
  copy_words8(&source, source_header);
  level_difference = 0;
  pointer_level = 0;
  while ( 2 )
  {
    if ( !type_header.derivation_count )
      goto LABEL_42;
    target_kind = ccm_derivation_kind(&type_header);
    source_kind = ccm_derivation_kind(&source);
    if ( (mode & 0x20) != 0 )
    {
      kind_mask = target_kind ^ source_kind;
      if ( (target_kind ^ source_kind) == 1 || kind_mask == 2 )
      {
        level_difference = kind_mask ^ 3;
        mode &= ~0x20u;
      }
    }
    if ( source_kind == target_kind
      || (mode & 0x21) == 0
      && (kind_mask = target_kind ^ source_kind, (((unsigned __int8)target_kind ^ (unsigned __int8)source_kind) & 0x1C) == 0)
      && (target_kind & 0x1C) != 0
      && (source_kind & 0x1C) != 0
      && (!level_difference || ((source_kind | level_difference) & kind_mask) == 0) )
    {
      if ( (mode & 0x10) != 0 )
        mode |= 1u;
      kind_case = ccm_derivation_kind(&type_header) - 2;
      switch ( kind_case )
      {
        case 0:
          source_parameters = (SdsNominalRecordCandidate *)ccm_function_descriptor(&source);
          target_parameters = (SdsNominalRecordCandidate *)ccm_function_descriptor(&type_header);
          if ( parameters_assignable(target_parameters, source_parameters, mode) )
          {
            if ( (mode & 0x40) != 0 )
              fcnargmrg(&type_header, &source);
            goto LABEL_40;
          }
          result = 0;
          break;
        case 1:
          if ( !ccm_header_mode_word(&type_header) )
            goto LABEL_40;
          if ( !ccm_header_mode_word(&source) )
            goto LABEL_40;
          source_array_extent = ccm_header_mode_word(&source);
          if ( source_array_extent == ccm_header_mode_word(&type_header) )
            goto LABEL_40;
          result = 0;
          break;
        case 14:
        case 15:
        case 16:
        case 17:
          source_member_owner = struct_descriptor(&source);
          if ( source_member_owner == struct_descriptor(&type_header) )
            goto LABEL_40;
          result = 0;
          break;
        default:
          if ( (target_kind & 8) != 0
            || (mode & 4) == 0
            || type_header.derivation_count != 1
            || source.derivation_count != 1
            || (type_header.kind_qualifiers & 0xF) != 1 && (source.kind_qualifiers & 0xF) != 1 )
          {
LABEL_40:
            pointer_level = ccm_derivation_kind(&type_header) & 4;
            ccm_header_base_step(&type_header, &type_header);
            ccm_header_base_step(&source, &source);
            continue;
          }
          result = 1;
          break;
      }
    }
    else
    {
LABEL_42:
      if ( type_header.derivation_count || source.derivation_count )
      {
        if ( (mode & 4) != 0 && pointer_level )
        {
          if ( type_header.derivation_count || (type_header.kind_qualifiers & 0xF) != 1 )
            return !source.derivation_count
                && (source.kind_qualifiers & 0xF) == 1
                && ccm_derivation_kind(&type_header) != 2;
          else
            return ccm_derivation_kind(&source) != 2;
        }
        else
        {
          return 0;
        }
      }
      else
      {
        if ( (mode & 0x21) != 0 )
          kind_mask = 239;
        else
          kind_mask = 47;
        if ( (type_header.kind_qualifiers & 0xF) == 2 || (source.kind_qualifiers & 0xF) == 2 )
          kind_mask |= 0x10u;
        if ( (mode & 0x20) != 0 )
        {
          kind_mask ^= type_header.kind_qualifiers & 0xC0;
        }
        else if ( level_difference == 1 )
        {
          kind_mask |= 0x40u;
        }
        else if ( level_difference == 2 )
        {
          kind_mask |= 0x80u;
        }
        type_header.kind_qualifiers &= kind_mask;
        source.kind_qualifiers &= kind_mask;
        if ( source.kind_qualifiers == type_header.kind_qualifiers )
        {
          switch ( type_header.kind_qualifiers & 0xF )
          {
            case 9:
            case 0xA:
            case 0xC:
              source_descriptor = struct_descriptor(&source);
              target_descriptor = struct_descriptor(&type_header);
              result = unset_or_equal(target_descriptor, source_descriptor);
              break;
            case 0xB:
              source_bit_field_mode = ccm_header_mode_word(&source);
              result = source_bit_field_mode == ccm_header_mode_word(&type_header);
              break;
            default:
              result = 1;
              break;
          }
        }
        else
        {
          return 0;
        }
      }
    }
    return result;
  }
}
