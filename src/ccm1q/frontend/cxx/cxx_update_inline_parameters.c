/* Pairs the old and new formal records and remaps references in the saved inline body. The only caller discards the original incidental EAX result. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **, SdsSymbol **);
extern char __cdecl ccm_template_error(char *);
extern char str_cxxinlargs[];
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
extern const SdsNameListBlock *cxx_inline_fragments;
extern int cxx_saved_inline_count;
extern void __cdecl cxx_remap_inline_parameter_nodes(SdsExpression *, SdsSymbol *const *, SdsSymbol *const *, int);
void __cdecl cxx_update_inline_parameters(int inline_index, SdsSymbol *old_parameters, SdsSymbol *new_parameters);

void __cdecl cxx_update_inline_parameters(int inline_index, SdsSymbol *old_parameters, SdsSymbol *new_parameters)
{
  SdsSymbol *old_slots[8];
  SdsSymbol *new_slots[8];
  int old_count = 0;
  int new_count = 0;

  while ( (*next_parameter_record(&old_parameters, &old_parameters))->record_class != SDS_SYMBOL_FORMAL_END )
    old_slots[old_count++] = old_parameters;
  while ( (*next_parameter_record(&new_parameters, &new_parameters))->record_class != SDS_SYMBOL_FORMAL_END )
    new_slots[new_count++] = new_parameters;
  if ( old_count != new_count )
    ccm_template_error(str_cxxinlargs);

  SdsExpression *root = (SdsExpression *)get_compiler_list_entry(cxx_inline_fragments, inline_index, cxx_saved_inline_count, 0);
  cxx_remap_inline_parameter_nodes(root, old_slots, new_slots, new_count);
}
