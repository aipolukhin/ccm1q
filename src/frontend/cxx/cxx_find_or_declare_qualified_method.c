/* Qualifies a member name, looks up the matching type and inserts a declaration into the class scope when absent. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text[256];
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int, int);
extern int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *symbol);
extern short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *, short);
extern int __cdecl ccm_install_internal_symbol(int, int);
SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *member_record, SdsClassLookupState *scope);

SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *member_record, SdsClassLookupState *scope)
{
  int synthesized_name;
  SdsTypeHeader requested_type;
  SdsSymbol *symbol;

  synthesized_name = 0;
  lib_strcpy(identifier_text, member_record->name);
  if ( !identifier_text[0] || identifier_text[0] == '~' && !identifier_text[1] )
  {
    synthesized_name = 1;
    cxx_append_identifier_component(scope->scopes[scope->depth - 1]->name);
  }
  cxx_prefix_scope_to_identifier(scope);
  copy_words8((unsigned int *)&requested_type, (const unsigned int *)&member_record->type_header);
  symbol = find_symbol_of_type(0, &requested_type);
  if ( !symbol )
  {
    symbol = (SdsSymbol *)declare_implicit_symbol(&requested_type, 0, 1);
    cxx_set_symbol_scope_id(symbol, cxx_symbol_scope_id(scope->scopes[0]));
    if ( cxx_symbol_scope_id(symbol) )
    {
      unlink_internal_symbol_from_hash(symbol);
      cxx_insert_symbol_at_scope(symbol, cxx_symbol_scope_id(symbol));
      ccm_install_internal_symbol((int)symbol, cxx_symbol_scope_id(symbol) + 1);
    }
    if ( (member_record->flags & 0x4000) != 0 )
      symbol->flags |= 1u;
  }
  if ( (member_record->flags & 0x4000) != 0 && (symbol->flags & 0x400) == 0 )
    symbol->flags |= 0x4000u;
  if ( synthesized_name )
    symbol->flags |= 0x8000u;
  return symbol;
}
