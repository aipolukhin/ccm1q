/* Checks an aggregate, its bases and its members for assignment that needs a synthesized class copy operation. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *cxx_user_assignment_operator;
extern SdsSymbol *__cdecl cxx_find_copy_assignment(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeader *declared_type);

int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeader *declared_type)
{
  SdsTypeHeader type_header;
  SdsSymbol *descriptor;
  SdsSymbol *record;

  copy_words8((unsigned int *)&type_header, (const unsigned int *)declared_type);
  while ( ccm_derivation_kind(&type_header) == 3 )
    ccm_header_base_step(&type_header, &type_header);
  if ( is_struct_or_union_type(&type_header) )
  {
    descriptor = (SdsSymbol *)struct_descriptor(&type_header);
    cxx_user_assignment_operator = cxx_find_copy_assignment(descriptor);
    if ( cxx_user_assignment_operator )
      return 1;
    record = cxx_find_virtual_base_list(descriptor);
    if ( record )
      return 1;
    record = cxx_find_vtable_pointer(descriptor);
    if ( record )
      return 1;
    record = descriptor;
    while ( 1 )
    {
      record = next_base_class_record(record);
      if ( !record )
        break;
      if ( cxx_subobject_requires_copy_assignment(&record->type_header) )
        return 1;
    }
    record = descriptor;
    while ( 1 )
    {
      next_member_record(&record, &record);
      if ( !record || record->record_class != SDS_SYMBOL_MEMBER )
        break;
      if ( (record->flags & 0x2002000) == 0 && cxx_subobject_requires_copy_assignment(&record->type_header) )
        return 1;
    }
  }
  return 0;
}
