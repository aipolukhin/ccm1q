#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);

int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type)
{
  int aggregate_kind;
  SdsTypeHeader normalized_type;
  SdsSymbol *class_record;
  SdsSymbol *member_scan;

  copy_words8((unsigned int *)&normalized_type, (const unsigned int *)input_type);
  while ( ccm_derivation_kind(&normalized_type) == 3 )
    ccm_header_base_step(&normalized_type, &normalized_type);
  if ( normalized_type.derivation_count )
    return 0;
  aggregate_kind = normalized_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  if ( aggregate_kind != 10 && aggregate_kind != 12 )
    return 0;
  class_record = (SdsSymbol *)struct_descriptor(&normalized_type);
  if ( cxx_find_class_destructor(class_record) )
    return 1;
  member_scan = class_record;
  while ( 1 )
  {
    member_scan = next_base_class_record(member_scan);
    if ( !member_scan )
      break;
    if ( cxx_type_needs_destruction(&member_scan->type_header) )
      return 1;
  }
  member_scan = class_record;
  while ( 1 )
  {
    next_member_record(&member_scan, &member_scan);
    if ( !member_scan || member_scan->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( (member_scan->flags & 0x2002000) == 0 && cxx_type_needs_destruction(&member_scan->type_header) )
      return 1;
  }
  return 0;
}
