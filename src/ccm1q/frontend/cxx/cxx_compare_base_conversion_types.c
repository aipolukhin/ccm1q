/* Compares the relative class base distances for two argument conversion types. */
#include "compiler_abi.h"
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_base_class_distance(SdsSymbol *, const SdsSymbol *);
extern int __cdecl class_object_or_reference(SdsTypeHeader *type_header, int);
int __cdecl cxx_compare_base_conversion_types(SdsTypeHeader *type_header, SdsTypeHeader *source, SdsTypeHeader *best_conversion_type, int rank_from_source);

int __cdecl cxx_compare_base_conversion_types(
        SdsTypeHeader *type_header,
        SdsTypeHeader *source,
        SdsTypeHeader *best_conversion_type,
        int rank_from_source)
{
  SdsTypeDescriptor *candidate_base;
  SdsTypeDescriptor *candidate_derived_class;
  SdsTypeDescriptor *previous_base;
  SdsTypeDescriptor *previous_derived_class;
  SdsTypeDescriptor *candidate_target_class;
  SdsTypeDescriptor *previous_target_class;
  int new_distance;
  int existing_distance;
  SdsTypeHeader destination;
  SdsTypeDescriptor *argument_class;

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
        new_distance = cxx_base_class_distance((SdsSymbol *)argument_class, (const SdsSymbol *)candidate_base);
      }
      else
      {
        candidate_target_class = argument_class;
        candidate_derived_class = struct_descriptor(&destination);
        new_distance = cxx_base_class_distance((SdsSymbol *)candidate_derived_class, (const SdsSymbol *)candidate_target_class);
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
          existing_distance = cxx_base_class_distance((SdsSymbol *)argument_class, (const SdsSymbol *)previous_base);
        }
        else
        {
          previous_target_class = argument_class;
          previous_derived_class = struct_descriptor(&destination);
          existing_distance = cxx_base_class_distance((SdsSymbol *)previous_derived_class, (const SdsSymbol *)previous_target_class);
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
