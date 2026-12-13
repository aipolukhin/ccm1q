/* Walks base records to compute the offset path to a requested base. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_base_offset(SdsSymbol *, SdsSymbol *, int *, int *);
extern int __cdecl ccm_missing_template_diagnostic(char *Format, int);
extern char str_bcl_off_virtual_base_offset_pro[];
int __cdecl cxx_search_base_offset(SdsSymbol *most_derived_class, SdsSymbol *search_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);

int __cdecl cxx_search_base_offset(
        SdsSymbol *most_derived_class,
        SdsSymbol *search_class,
        SdsSymbol *base_record,
        int *fixed_offset,
        int *virtual_pointer_offset)
{
  int nested_offset;
  int subclass_offset;
  SdsSymbol *record;
  SdsSymbol *nested_base_class;

  record = search_class;
  do
  {
    while ( 1 )
    {
      record = next_base_class_record(record);
      if ( !record )
        return -1;
      nested_base_class = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
      if ( (record->flags & 0x2000000) != 0 )
        break;
      if ( record == base_record )
        return record->payload;
      subclass_offset = cxx_search_base_offset(most_derived_class, nested_base_class, base_record, fixed_offset, virtual_pointer_offset);
      if ( subclass_offset != -1 )
        return subclass_offset + record->payload;
    }
    subclass_offset = cxx_search_base_offset(most_derived_class, nested_base_class, base_record, fixed_offset, virtual_pointer_offset);
  }
  while ( subclass_offset == -1 );
  if ( *fixed_offset == -1 )
  {
    subclass_offset += cxx_base_offset(most_derived_class, record, fixed_offset, virtual_pointer_offset);
    if ( *fixed_offset != -1 )
    {
      *fixed_offset += cxx_base_offset(nested_base_class, base_record, &nested_offset, 0);
      if ( nested_offset != -1 )
        ccm_missing_template_diagnostic(str_bcl_off_virtual_base_offset_pro, nested_offset);
    }
  }
  return subclass_offset;
}
