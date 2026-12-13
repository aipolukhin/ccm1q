/* Checks for copy construction, virtual structure or a nontrivial base or member after unwrapping array element types. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern unsigned int copy_words8(unsigned int *, const unsigned int *);
extern void ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern int ccm_derivation_kind(SdsTypeHeader *);
extern SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *);
extern SdsSymbol *cxx_find_copy_constructor(SdsSymbol *);
extern SdsSymbol *cxx_find_virtual_base_list(SdsSymbol *);
extern SdsSymbol *cxx_find_vtable_pointer(SdsSymbol *);
extern SdsSymbol *next_base_class_record(SdsSymbol *);
extern SdsSymbol **next_member_record(SdsSymbol **, SdsSymbol **);
extern int is_struct_or_union_type(const SdsTypeHeader *);
int cxx_passes_class_copy(const SdsTypeHeader *source_type)
{
  SdsTypeHeader element_type;
  copy_words8((unsigned int *)&element_type, (const unsigned int *)source_type);
  while ( ccm_derivation_kind(&element_type) == 3 )
    ccm_header_base_step(&element_type, &element_type);
  if ( !is_struct_or_union_type(&element_type) )
    return 0;

  SdsSymbol *class_record = (SdsSymbol *)struct_descriptor(&element_type);
  if ( cxx_find_copy_constructor(class_record) || cxx_find_virtual_base_list(class_record) || cxx_find_vtable_pointer(class_record) )
    return 1;
  for ( SdsSymbol *base = next_base_class_record(class_record); base; base = next_base_class_record(base) )
  {
    if ( cxx_passes_class_copy(&base->type_header) )
      return 1;
  }
  SdsSymbol *member = class_record;
  for ( ;; )
  {
    next_member_record(&member, &member);
    if ( !member || member->record_class != SDS_SYMBOL_MEMBER )
      return 0;
    if ( (member->flags & 0x02002000) == 0 && cxx_passes_class_copy(&member->type_header) )
      return 1;
  }
}
