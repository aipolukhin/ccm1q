/* Tests a class for a virtual base, virtual table pointer or subobject with nontrivial copy assignment. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);
extern SdsSymbol *__cdecl cxx_find_vtable_pointer(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern int __cdecl cxx_subobject_requires_copy_assignment(const SdsTypeHeader *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int __cdecl cxx_class_requires_copy_assignment(SdsSymbol *descriptor);

int __cdecl cxx_class_requires_copy_assignment(SdsSymbol *descriptor)
{
  SdsSymbol *record;

  if ( cxx_has_virtual_base(descriptor) || cxx_find_vtable_pointer(descriptor) )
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
  return 0;
}
