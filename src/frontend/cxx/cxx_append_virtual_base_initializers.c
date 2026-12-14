/* Walks direct bases and compiler-created virtual base records to append virtual base pointer initializers. */
#include "compiler_abi.h"
#include "cxx_record_types.h"
#include "symbol_kinds.h"

SdsSymbol *next_base_class_record(SdsSymbol *record);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int lib_strcmp(const char *Str1, const char *Str2);
extern char str_ivbp[];
SdsSymbol *cxx_find_virtual_base_list(SdsSymbol *class_record);
extern char str_vbas[];

void cxx_append_virtual_base_initializers(
        SdsExpression **initializer_chain,
        SdsExpression *object_expression,
        SdsSymbol *descriptor,
        SdsSymbol *current_base,
        int base_offset)
{
  SdsSymbol *direct_base_type;
  SdsSymbol *virtual_base_type;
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
      cxx_append_virtual_base_pointer_assignment(initializer_chain, object_expression, descriptor, &record->type_header, base_offset + record->payload);
    }
    else
    {
      direct_base_offset = base_offset + record->payload;
      direct_base_type = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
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
        cxx_append_virtual_base_pointer_assignment(initializer_chain, object_expression, descriptor, &record->type_header, base_offset + record->payload);
        next_member_record(&record, &record);
      }
      while ( record && record->record_class == SDS_SYMBOL_MEMBER && !lib_strcmp(record->name, str_ivbp) );
    }
  }
  if ( current_base == descriptor )
  {
    record = cxx_find_virtual_base_list(descriptor);
    if ( record )
    {
      while ( 1 )
      {
        next_member_record(&record, &record);
        if ( !record || record->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( !lib_strcmp(record->name, str_vbas) )
        {
          virtual_base_offset = record->payload;
          virtual_base_type = (SdsSymbol *)ccm_function_descriptor(&record->type_header);
          cxx_append_virtual_base_initializers(initializer_chain, object_expression, descriptor, virtual_base_type, virtual_base_offset);
        }
      }
    }
  }
}
