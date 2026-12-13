/* Checks base and aggregate member types for a copy operation that accepts a const source. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl cxx_type_can_copy_const(SdsTypeHeader *type_header, int);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
int __cdecl cxx_subobjects_can_copy_const(SdsSymbol *class_record, int assignment_operation);

int __cdecl cxx_subobjects_can_copy_const(SdsSymbol *class_record, int assignment_operation)
{
  SdsSymbol *record;

  record = class_record;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( !cxx_type_can_copy_const(&record->type_header, assignment_operation) )
      return 0;
  }
  record = class_record;
  while ( 1 )
  {
    next_member_record(&record, &record);
    if ( !record || record->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( (record->flags & 0x2002000) == 0
      && is_struct_or_union_type(&record->type_header)
      && !cxx_type_can_copy_const(&record->type_header, assignment_operation) )
    {
      return 0;
    }
  }
  return 1;
}
