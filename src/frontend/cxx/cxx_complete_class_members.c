/* Reverses the saved class lists, completes default arguments and inline methods, and restores the surrounding lookup state. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int cxx_saved_member_positions[16];
extern SdsNameListBlock *cxx_class_scopes[16];
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head);
extern SdsSymbol *cxx_function_record;
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern SdsClassLookupState cxx_class_depth;
extern void __cdecl cxx_complete_class_default_arguments(SdsSymbol *);
extern void __cdecl cxx_emit_class_inline_bodies(SdsSymbol *);
extern SdsSymbol *cxx_current_class;
SdsSymbol *__cdecl cxx_complete_class_members(SdsSymbol *class_record);

SdsSymbol *__cdecl cxx_complete_class_members(SdsSymbol *class_record)
{
  for ( int depth = 0; depth < 16; ++depth )
  {
    cxx_saved_member_positions[depth] = 0;
    if ( cxx_class_scopes[depth] )
      cxx_class_scopes[depth] = reverse_symbol_list_blocks(cxx_class_scopes[depth]);
  }
  SdsSymbol *saved_context = cxx_function_record;
  SdsClassLookupState saved_scopes;
  cxx_copy_lookup_state(&saved_scopes, &cxx_class_depth);
  cxx_class_depth.depth = 0;

  cxx_complete_class_default_arguments(class_record);
  cxx_emit_class_inline_bodies(class_record);

  cxx_copy_lookup_state(&cxx_class_depth, &saved_scopes);
  cxx_current_class = cxx_class_depth.depth ? cxx_class_depth.scopes[0] : 0;
  cxx_function_record = saved_context;
  return saved_context;
}
