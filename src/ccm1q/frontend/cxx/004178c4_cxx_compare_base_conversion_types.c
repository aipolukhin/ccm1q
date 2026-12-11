/* 004178c4 cxx_compare_base_conversion_types (READ: IDA. Compares the relative class base distances for two argument conversion types.) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_base_class_distance(SdsNominalRecordCandidate *, const SdsNominalRecordCandidate *) __asm__("FUN_00417b14");
extern BOOL __cdecl class_object_or_reference(SdsTypeHeaderCandidate *type_header, int) __asm__("FUN_00417813");
int __cdecl cxx_compare_base_conversion_types(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *best_conversion_type, BOOL rank_from_source) __asm__("FUN_004178c4");

int __cdecl cxx_compare_base_conversion_types(
        SdsTypeHeaderCandidate *type_header,
        SdsTypeHeaderCandidate *source,
        SdsTypeHeaderCandidate *best_conversion_type,
        BOOL rank_from_source)
{
  SdsTypeDescriptorCandidate *candidate_base;
  SdsTypeDescriptorCandidate *candidate_derived_class;
  SdsTypeDescriptorCandidate *previous_base;
  SdsTypeDescriptorCandidate *previous_derived_class;
  SdsTypeDescriptorCandidate *candidate_target_class;
  SdsTypeDescriptorCandidate *previous_target_class;
  int new_distance;
  int existing_distance;
  SdsTypeHeaderCandidate destination;
  SdsTypeDescriptorCandidate *argument_class;

  if ( derivation_has_kind16(type_header) )
    rank_from_source = !rank_from_source;
  if ( class_object_or_reference(type_header, 1) )
  {
    if ( class_object_or_reference(best_conversion_type, 1) )
    {
      if ( header_is_pointer(source) )
        ccm_header_base_step(source, &destination);
      else
        copy_words8(&destination, source);
      argument_class = struct_descriptor(&destination);
      if ( derivation_has_kind16(type_header) )
        copy_words8(&destination, type_header);
      else
        ccm_header_base_step(type_header, &destination);
      if ( rank_from_source )
      {
        candidate_base = struct_descriptor(&destination);
        new_distance = cxx_base_class_distance((SdsNominalRecordCandidate *)argument_class, (const SdsNominalRecordCandidate *)candidate_base);
      }
      else
      {
        candidate_target_class = argument_class;
        candidate_derived_class = struct_descriptor(&destination);
        new_distance = cxx_base_class_distance((SdsNominalRecordCandidate *)candidate_derived_class, (const SdsNominalRecordCandidate *)candidate_target_class);
      }
      if ( new_distance )
      {
        if ( derivation_has_kind16(best_conversion_type) )
          copy_words8(&destination, best_conversion_type);
        else
          ccm_header_base_step(best_conversion_type, &destination);
        if ( rank_from_source )
        {
          previous_base = struct_descriptor(&destination);
          existing_distance = cxx_base_class_distance((SdsNominalRecordCandidate *)argument_class, (const SdsNominalRecordCandidate *)previous_base);
        }
        else
        {
          previous_target_class = argument_class;
          previous_derived_class = struct_descriptor(&destination);
          existing_distance = cxx_base_class_distance((SdsNominalRecordCandidate *)previous_derived_class, (const SdsNominalRecordCandidate *)previous_target_class);
        }
        if ( existing_distance >= new_distance )
        {
          if ( existing_distance <= new_distance )
          {
            return 0;
          }
          else
          {
            copy_words8(best_conversion_type, type_header);
            return 1;
          }
        }
        else
        {
          return -1;
        }
      }
      else
      {
        return -1;
      }
    }
    else
    {
      copy_words8(best_conversion_type, type_header);
      return 1;
    }
  }
  else if ( class_object_or_reference(best_conversion_type, 1) )
  {
    return -1;
  }
  else
  {
    return 0;
  }
}
