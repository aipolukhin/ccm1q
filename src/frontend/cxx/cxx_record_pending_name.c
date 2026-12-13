/* Looks up an identifier outside the innermost class and adds a resolved symbol if its name is absent from the pending list. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **, int *, int *, void *, char);
extern int __cdecl ccm_find_internal_symbol(char);
extern SdsSymbol *__cdecl find_identifier_in_record_list(const void *);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending);

void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending)
{
  SdsClassLookupState search;
  cxx_copy_lookup_state(&search, &cxx_class_depth);
  if ( search.depth )
    --search.depth;

  SdsTypeHeader *path;
  int status;
  int inherited_access;
  SdsSymbol *symbol = cxx_find_in_lookup_scopes(&path, &status, &inherited_access, &search, 2);
  if ( !symbol )
    symbol = (SdsSymbol *)ccm_find_internal_symbol(1);
  if ( !symbol )
    return 0;

  SdsSymbol *previous = find_identifier_in_record_list(*pending);
  if ( previous )
    return previous;
  return append_symbol_to_block_list(symbol, pending);
}
