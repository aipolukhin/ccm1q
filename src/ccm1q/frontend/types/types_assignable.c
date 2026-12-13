#include "compiler_abi.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern void __cdecl fcnargmrg(SdsTypeHeader *type_header, SdsTypeHeader *);
extern unsigned int __cdecl parameters_assignable(SdsSymbol *cursor, SdsSymbol *start, int);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl unset_or_equal(SdsTypeDescriptor *, SdsTypeDescriptor *);
int __cdecl types_assignable(unsigned int *target_header, unsigned int *source_header, int mode);

int __cdecl types_assignable(unsigned int *target_header, unsigned int *source_header, int mode)
{
  int result;
  SdsTypeDescriptor *source_member_owner;
  unsigned int source_array_extent;
  SdsSymbol *target_parameters;
  SdsTypeDescriptor *target_descriptor;
  unsigned int source_bit_field_mode;
  SdsSymbol *source_parameters;
  SdsTypeDescriptor *source_descriptor;
  int kind_case;
  SdsTypeHeader source;
  SdsTypeHeader type_header;
  int source_kind;
  int target_kind;
  int level_difference;
  int pointer_level;
  int kind_mask;

  copy_words8(&type_header, target_header);
  copy_words8(&source, source_header);
  level_difference = 0;
  pointer_level = 0;
  while ( 2 )
  {
    if ( !type_header.derivation_count )
      goto compare_remaining_derivations;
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
      && (kind_mask = target_kind ^ source_kind, (((unsigned char)target_kind ^ (unsigned char)source_kind) & 0x1C) == 0)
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
          source_parameters = (SdsSymbol *)ccm_function_descriptor(&source);
          target_parameters = (SdsSymbol *)ccm_function_descriptor(&type_header);
          if ( parameters_assignable(target_parameters, source_parameters, mode) )
          {
            if ( (mode & 0x40) != 0 )
              fcnargmrg(&type_header, &source);
            goto descend_pointer_types;
          }
          result = 0;
          break;
        case 1:
          if ( !ccm_header_mode_word(&type_header) )
            goto descend_pointer_types;
          if ( !ccm_header_mode_word(&source) )
            goto descend_pointer_types;
          source_array_extent = ccm_header_mode_word(&source);
          if ( source_array_extent == ccm_header_mode_word(&type_header) )
            goto descend_pointer_types;
          result = 0;
          break;
        case 14:
        case 15:
        case 16:
        case 17:
          source_member_owner = struct_descriptor(&source);
          if ( source_member_owner == struct_descriptor(&type_header) )
            goto descend_pointer_types;
          result = 0;
          break;
        default:
          if ( (target_kind & 8) != 0
            || (mode & 4) == 0
            || type_header.derivation_count != 1
            || source.derivation_count != 1
            || (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID && (source.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID )
          {
descend_pointer_types:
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
compare_remaining_derivations:
      if ( type_header.derivation_count || source.derivation_count )
      {
        if ( (mode & 4) != 0 && pointer_level )
        {
          if ( type_header.derivation_count || (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID )
            return !source.derivation_count
                && (source.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_VOID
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
        if ( (type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR || (source.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR )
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
          switch ( type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK )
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
