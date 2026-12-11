/* 00414cfe cxx_find_or_declare_qualified_method (READ: IDA. Qualifies a member name, looks up the matching type and inserts a declaration into the class scope when absent.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope) __asm__("FUN_0042f21e");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00434dc5");
extern int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *symbol) __asm__("FUN_0042ffa2");
extern short __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *, short) __asm__("FUN_0042ff5d");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member_record, SdsClassLookupState *scope) __asm__("FUN_00414cfe");

SdsNominalRecordCandidate *__cdecl cxx_find_or_declare_qualified_method(SdsNominalRecordCandidate *member_record, SdsClassLookupState *scope)
{
  int synthesized_name;
  SdsTypeHeaderCandidate requested_type;
  SdsNominalRecordCandidate *symbol;

  synthesized_name = 0;
  lib_strcpy(identifier_text, member_record->name_prefix_30);
  if ( !identifier_text[0] || identifier_text[0] == '~' && !identifier_text[1] )
  {
    synthesized_name = 1;
    cxx_append_identifier_component(scope->scopes[scope->depth - 1]->name_prefix_30);
  }
  cxx_prefix_scope_to_identifier(scope);
  copy_words8((_DWORD *)&requested_type, (const _DWORD *)&member_record->type_header_18);
  symbol = find_symbol_of_type(0, &requested_type);
  if ( !symbol )
  {
    symbol = (SdsNominalRecordCandidate *)declare_implicit_symbol(&requested_type, 0, 1);
    cxx_set_symbol_scope_id(symbol, cxx_symbol_scope_id(scope->scopes[0]));
    if ( cxx_symbol_scope_id(symbol) )
    {
      unlink_internal_symbol_from_hash(symbol);
      cxx_insert_symbol_at_scope(symbol, cxx_symbol_scope_id(symbol));
      ccm_install_internal_symbol((int)symbol, cxx_symbol_scope_id(symbol) + 1);
    }
    if ( (member_record->flags_08 & 0x4000) != 0 )
      symbol->flags_08 |= 1u;
  }
  if ( (member_record->flags_08 & 0x4000) != 0 && (symbol->flags_08 & 0x400) == 0 )
    symbol->flags_08 |= 0x4000u;
  if ( synthesized_name )
    symbol->flags_08 |= 0x8000u;
  return symbol;
}
