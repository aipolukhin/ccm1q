/* Resolves nested class owners and matches the outermost class against the first active scope entry. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **, SdsSymbol **);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
int __cdecl cxx_type_has_outermost_scope(SdsSymbol *descriptor, const SdsClassLookupState *scope);

int __cdecl cxx_type_has_outermost_scope(SdsSymbol *descriptor, const SdsClassLookupState *scope)
{
  if ( !scope->depth )
    return 0;
  while ( descriptor->flags & 0x2000u )
  {
    SdsSymbol *cursor = descriptor;
    int end_class = descriptor->record_class == SDS_SYMBOL_STRUCT_TAG ? 'u' : 'w';
    do
      next_member_record(&cursor, &cursor);
    while ( cursor && cursor->record_class != end_class );

    if ( !cursor || !cursor->type_header.kind_qualifiers || !scope->depth )
      return 0;
    descriptor = (SdsSymbol *)ccm_function_descriptor(&cursor->type_header);
  }
  return scope->scopes[0] == descriptor;
}
