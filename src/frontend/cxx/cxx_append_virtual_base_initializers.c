/* Walks direct bases and compiler-created virtual base records to append virtual base pointer initializers. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern void __cdecl cxx_append_virtual_base_pointer_assignment(SdsExpression **, int, SdsSymbol *, unsigned int *, unsigned int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_ivbp[];
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *class_record);
extern char str_vbas[];
SdsSymbol *__cdecl cxx_append_virtual_base_initializers(int initializer_chain, int object_expression, SdsSymbol *descriptor, SdsSymbol *current_base, int base_offset);

SdsSymbol *__cdecl cxx_append_virtual_base_initializers(
        int initializer_chain,
        int object_expression,
        SdsSymbol *descriptor,
        SdsSymbol *current_base,
        int base_offset)
{
  unsigned int direct_base_type;
  SdsSymbol *result;
  unsigned int virtual_base_type;
  int direct_base_offset;
  int virtual_base_offset;
  SdsSymbol *record;

  record = current_base;
  while ( 1 )
  {
    record = next_base_class_record(record);
    if ( !record )
      break;
    if ( (record->flags & 0x2000000) != 0 )
    {
      cxx_append_virtual_base_pointer_assignment((SdsExpression **)initializer_chain, object_expression, descriptor, (unsigned int *)&record->type_header, base_offset + record->payload);
    }
    else
    {
      direct_base_offset = base_offset + record->payload;
      direct_base_type = ccm_function_descriptor(&record->type_header);
      cxx_append_virtual_base_initializers(initializer_chain, object_expression, descriptor, direct_base_type, direct_base_offset);
    }
  }
  record = current_base;
  while ( 1 )
  {
    next_member_record(&record, &record);
    if ( !record || record->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strcmp(record->name, str_ivbp) )
    {
      do
      {
        cxx_append_virtual_base_pointer_assignment((SdsExpression **)initializer_chain, object_expression, descriptor, (unsigned int *)&record->type_header, base_offset + record->payload);
        next_member_record(&record, &record);
      }
      while ( record && record->record_class == SDS_SYMBOL_MEMBER && !lib_strcmp(record->name, str_ivbp) );
    }
  }
  result = descriptor;
  if ( current_base == descriptor )
  {
    result = cxx_find_virtual_base_list(descriptor);
    record = result;
    if ( result )
    {
      while ( 1 )
      {
        result = (SdsSymbol *)next_member_record(&record, &record);
        if ( !record )
          break;
        result = (SdsSymbol *)record->record_class;
        if ( result != (SdsSymbol *)98 )
          break;
        if ( !lib_strcmp(record->name, str_vbas) )
        {
          virtual_base_offset = record->payload;
          virtual_base_type = ccm_function_descriptor(&record->type_header);
          cxx_append_virtual_base_initializers(initializer_chain, object_expression, descriptor, virtual_base_type, virtual_base_offset);
        }
      }
    }
  }
  return result;
}
