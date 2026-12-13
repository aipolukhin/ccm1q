/* Finds the class context for a member function declarator, taking it from the last derivation or the current class lookup scope. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int name_lookup_cache[];
extern char identifier_text;
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *record, unsigned int flags);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern int nominal_record_unflagged(void);
extern int cxx_explicit_scope;
extern char member_storage_class;
extern int cxx_scope_qualifier;
extern int cxx_operator_symbol;
extern SdsSymbol *cxx_current_class;
SdsSymbol *__cdecl cxx_member_function_scope(const SdsDerivationEntry *derivations, int entry_count);

SdsSymbol *__cdecl cxx_member_function_scope(const SdsDerivationEntry *derivations, int entry_count)
{
  if ( entry_count )
  {
    const SdsDerivationEntry *last = &derivations[entry_count - 1];
    if ( (last->kind_or_flags & 0x10) != 0 )
      return (SdsSymbol *)last->polymorphic_payload;
    if ( (last->kind_or_flags & 0xC) != 0 )
      return 0;
  }

  const short depth = CCM1Q_LOW_I16(name_lookup_cache[0]);
  if ( !depth )
    return 0;
  SdsSymbol *class_scope = (SdsSymbol *)name_lookup_cache[depth];
  if ( !identifier_text )
    return class_scope;

  if ( cxx_current_class == class_scope && !class_scope->payload )
  {
    if ( cxx_scope_qualifier && (cxx_operator_symbol == 'u' || cxx_operator_symbol == 'r') )
      return 0;
    if ( member_storage_class && member_storage_class != '~' )
      return 0;
    return class_scope;
  }

  if ( !nominal_record_unflagged() && !cxx_explicit_scope )
    return 0;
  if ( !lib_strcmp(class_scope->name, &identifier_text) )
    return class_scope;

  for ( SdsSymbol *member_candidate = cxx_find_nested_tag(class_scope, 0); member_candidate;
        member_candidate = cxx_next_same_name_in_scope(member_candidate, 0) )
  {
    if ( member_candidate->record_class == SDS_SYMBOL_MEMBER && (member_candidate->flags & 0x2000000) == 0 )
      return class_scope;
  }
  return 0;
}
