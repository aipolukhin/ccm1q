/* Looks up the virtual table symbol in its class scope or declares it with the supplied type. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern unsigned short *scope_stack_top;
extern int __cdecl ccm_find_internal_symbol(char);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern char identifier_text;
extern int ccm_new_internal_name_id();
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl ccm_install_internal_symbol(int, int);
SdsSymbol *__cdecl cxx_get_or_declare_vtable_symbol(SdsSymbol *class_record, int look_up_in_class_scope, const SdsTypeHeader *table_type);

SdsSymbol *__cdecl cxx_get_or_declare_vtable_symbol(SdsSymbol *class_record, int look_up_in_class_scope, const SdsTypeHeader *table_type)
{
  SdsClassLookupState lookup_state;
  lookup_state.depth = 0;
  cxx_push_class_scope(&lookup_state, class_record);
  if ( look_up_in_class_scope && cxx_symbol_scope_id(lookup_state.scopes[0]) )
  {
    scope_stack_top -= 2;
    scope_stack_top[0] = cxx_symbol_scope_id(lookup_state.scopes[0]);
    scope_stack_top[1] = 0;
  }
  SdsSymbol *symbol = (SdsSymbol *)ccm_find_internal_symbol(0);
  if ( look_up_in_class_scope && cxx_symbol_scope_id(lookup_state.scopes[0]) )
    scope_stack_top += 2;

  if ( symbol )
  {
    if ( look_up_in_class_scope )
      symbol->record_class = 8;
  }
  else
  {
    ccm_create_internal_symbol((unsigned int *)&symbol, &identifier_text, look_up_in_class_scope ? 8 : 1, 1);
    *nominal_record_label_slot(symbol) = ccm_new_internal_name_id();
    copy_words8((unsigned int *)&symbol->type_header, (const unsigned int *)table_type);
    const unsigned short scope_number = cxx_symbol_scope_id(lookup_state.scopes[0]);
    cxx_set_symbol_scope_id(symbol, scope_number);
    ccm_install_internal_symbol((int)symbol, scope_number + 1);
  }
  return symbol;
}
