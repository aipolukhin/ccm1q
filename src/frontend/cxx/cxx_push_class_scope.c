/* Appends enclosing classes recursively, then adds the class to the active lookup scopes. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
char ccm_raw_template_message(char *Source);
extern char str_maximum_number_of_class_qualifie[];
SdsClassLookupState *cxx_push_class_scope(SdsClassLookupState *lookup_state, SdsSymbol *class_record)
{
  SdsSymbol *enclosing_class;
  int closing_record_class;
  SdsSymbol *end_record;
  SdsSymbol *record_scan;

  if ( (class_record->flags & SDS_CLASS_NESTED) != 0 )
  {
    record_scan = class_record;
    closing_record_class = class_record->record_class == SDS_SYMBOL_STRUCT_TAG ? SDS_SYMBOL_STRUCT_END : SDS_SYMBOL_UNION_END;
    do
      next_member_record(&record_scan, &record_scan);
    while ( record_scan && record_scan->record_class != closing_record_class );
    if ( record_scan )
    {
      end_record = record_scan;
      if ( record_scan->type_header.kind_qualifiers )
      {
        if ( !lookup_state->depth
          || (record_scan = (SdsSymbol *)ccm_function_descriptor(&record_scan->type_header),
              lookup_state->scopes[lookup_state->depth - 1] != record_scan) )
        {
          enclosing_class = (SdsSymbol *)ccm_function_descriptor(&end_record->type_header);
          cxx_push_class_scope(lookup_state, enclosing_class);
        }
      }
    }
  }
  if ( lookup_state->depth == CXX_CLASS_SCOPE_LIMIT )
  {
    ccm_raw_template_message(str_maximum_number_of_class_qualifie);
    lookup_state->depth = CXX_CLASS_SCOPE_LIMIT - 1;
  }
  lookup_state->scopes[(lookup_state->depth)++] = class_record;
  return lookup_state;
}
