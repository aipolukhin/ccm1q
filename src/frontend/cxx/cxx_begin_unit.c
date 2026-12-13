#include "compiler_abi.h"
extern int cxx_deferred_definitions;
extern int cxx_static_constructor_list;
extern int cxx_static_destructor_list;
extern int cxx_deferred_virtual_thunks;
extern int cxx_static_initializers;
extern int cxx_static_objects;
extern int cxx_local_static_dtors;
extern int cxx_referenced_static_functions;
extern int cxx_virtual_call_classes;
extern int cxx_inline_owner_records;
extern int cxx_inline_fragments;
extern int cxx_inline_scope_markers;
extern int cxx_default_argument_fragments;
extern int cxx_default_argument_scope_markers;
extern int cxx_virtual_cast_thunk_groups;
extern int cxx_virtual_call_symbols;
extern int cxx_anonymous_member_paths;
extern SdsDerivationEntry *cxx_default_function_derivations;
extern int cxx_pending_names;
extern unsigned int __cdecl cxx_init_member_pointer_types(void);
extern int __cdecl cxx_declare_builtin_operator_new(void);
void __cdecl cxx_begin_unit(void);

void __cdecl cxx_begin_unit(void)
{
  cxx_deferred_definitions = 0;
  cxx_static_constructor_list = 0;
  cxx_static_destructor_list = 0;
  cxx_deferred_virtual_thunks = 0;
  cxx_static_initializers = 0;
  cxx_static_objects = 0;
  cxx_local_static_dtors = 0;
  cxx_referenced_static_functions = 0;
  cxx_virtual_call_classes = 0;
  cxx_inline_owner_records = 0;
  cxx_inline_fragments = 0;
  cxx_inline_scope_markers = 0;
  cxx_default_argument_fragments = 0;
  cxx_default_argument_scope_markers = 0;
  cxx_virtual_cast_thunk_groups = 0;
  cxx_virtual_call_symbols = 0;
  cxx_anonymous_member_paths = 0;
  cxx_default_function_derivations = 0;
  cxx_pending_names = 0;
  cxx_init_member_pointer_types();
  cxx_declare_builtin_operator_new();
}
