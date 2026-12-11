/* 004384da cxx_member_function_scope (READ: IDA. Finds the class context for a member function declarator, taking it from the last derivation or the current class lookup scope.) */
#include "ccm1q_raw.h"
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *record, unsigned int flags) __asm__("FUN_004305d4");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern BOOL nominal_record_unflagged(void) __asm__("FUN_0042a0a9");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern char member_storage_class __asm__("DAT_004bccd0");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
SdsNominalRecordCandidate *__cdecl cxx_member_function_scope(const SdsDerivationEntryCandidate *derivations, int entry_count) __asm__("FUN_004384da");

SdsNominalRecordCandidate *__cdecl cxx_member_function_scope(const SdsDerivationEntryCandidate *derivations, int entry_count)
{
  if ( entry_count )
  {
    const SdsDerivationEntryCandidate *last = &derivations[entry_count - 1];
    if ( (last->kind_or_flags & 0x10) != 0 )
      return (SdsNominalRecordCandidate *)last->polymorphic_payload;
    if ( (last->kind_or_flags & 0xC) != 0 )
      return nullptr;
  }

  const short depth = SLOWORD(name_lookup_cache[0]);
  if ( !depth )
    return nullptr;
  SdsNominalRecordCandidate *class_scope = (SdsNominalRecordCandidate *)name_lookup_cache[depth];
  if ( !identifier_text )
    return class_scope;

  if ( cxx_current_class == class_scope && !*(_DWORD *)&class_scope->flags_04 )
  {
    if ( cxx_scope_qualifier && (cxx_operator_symbol == 'u' || cxx_operator_symbol == 'r') )
      return nullptr;
    if ( member_storage_class && member_storage_class != '~' )
      return nullptr;
    return class_scope;
  }

  if ( !nominal_record_unflagged() && !cxx_explicit_scope )
    return nullptr;
  if ( !lib_strcmp(class_scope->name_prefix_30, &identifier_text) )
    return class_scope;

  for ( SdsNominalRecordCandidate *member_candidate = cxx_find_nested_tag(class_scope, 0); member_candidate;
        member_candidate = cxx_next_same_name_in_scope(member_candidate, 0) )
  {
    if ( member_candidate->record_class_14 == 'b' && (member_candidate->flags_08 & 0x2000000) == 0 )
      return class_scope;
  }
  return nullptr;
}
