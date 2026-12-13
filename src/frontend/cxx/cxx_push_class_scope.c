/* Appends enclosing classes recursively, then writes the class pointer to a 16-entry scope list with a signed count and entries at offset 4. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_maximum_number_of_class_qualifie[];
void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);

void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record)
{
  short *scope_count = lookup_state;
  SdsSymbol **scopes = (SdsSymbol **)((char *)lookup_state + 4);
  SdsSymbol *enclosing_class;
  int closing_record_class;
  SdsSymbol *end_record;
  SdsSymbol *record_scan;

  if ( (class_record->flags & 0x2000) != 0 )
  {
    record_scan = class_record;
    closing_record_class = class_record->record_class == SDS_SYMBOL_STRUCT_TAG ? 'u' : 'w';
    do
      next_member_record(&record_scan, &record_scan);
    while ( record_scan && record_scan->record_class != closing_record_class );
    if ( record_scan )
    {
      end_record = record_scan;
      if ( record_scan->type_header.kind_qualifiers )
      {
        if ( !*scope_count
          || (record_scan = (SdsSymbol *)ccm_function_descriptor(&record_scan->type_header),
              scopes[*scope_count - 1] != record_scan) )
        {
          enclosing_class = (SdsSymbol *)ccm_function_descriptor(&end_record->type_header);
          cxx_push_class_scope(lookup_state, enclosing_class);
        }
      }
    }
  }
  if ( *scope_count == 16 )
  {
    ccm_raw_template_message(str_maximum_number_of_class_qualifie);
    *scope_count = 15;
  }
  scopes[(*scope_count)++] = class_record;
  return lookup_state;
}
