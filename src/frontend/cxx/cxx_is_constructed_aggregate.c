/* Recognizes struct or union types with construction requirements from their flags, direct bases or recursively examined non-static members. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type);

int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *type)
{
  SdsSymbol *aggregate;
  SdsSymbol *member;

  if ( !is_struct_or_union_type(type) )
    return 0;
  aggregate = (SdsSymbol *)struct_descriptor(type);
  if ( (aggregate->flags & 0x10) != 0 || next_base_class_record(aggregate) )
    return 1;
  member = aggregate;
  while ( 1 )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( (member->flags & 0x2000000) == 0
      && (!member->name[0]
       && ((member->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_STRUCT || (member->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNION)
       || (member->flags & 0x1800) != 0
       || cxx_is_constructed_aggregate(&member->type_header)) )
    {
      return 1;
    }
  }
  return 0;
}
