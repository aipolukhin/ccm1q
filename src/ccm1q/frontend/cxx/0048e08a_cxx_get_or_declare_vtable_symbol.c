/* 0048e08a cxx_get_or_declare_vtable_symbol (READ: IDA. Looks up the virtual table symbol in its class scope or declares it with the supplied type.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern char identifier_text __asm__("DAT_004be4e0");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
SdsNominalRecordCandidate *__cdecl cxx_get_or_declare_vtable_symbol(SdsNominalRecordCandidate *class_record, int look_up_in_class_scope, const SdsTypeHeaderCandidate *table_type) __asm__("FUN_0048e08a");

SdsNominalRecordCandidate *__cdecl cxx_get_or_declare_vtable_symbol(SdsNominalRecordCandidate *class_record, int look_up_in_class_scope, const SdsTypeHeaderCandidate *table_type)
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
  SdsNominalRecordCandidate *symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
  if ( look_up_in_class_scope && cxx_symbol_scope_id(lookup_state.scopes[0]) )
    scope_stack_top += 2;

  if ( symbol )
  {
    if ( look_up_in_class_scope )
      symbol->record_class_14 = 8;
  }
  else
  {
    ccm_create_internal_symbol((_DWORD *)&symbol, &identifier_text, look_up_in_class_scope ? 8 : 1, 1);
    *nominal_record_label_slot(symbol) = ccm_new_internal_name_id();
    copy_words8((_DWORD *)&symbol->type_header_18, (const _DWORD *)table_type);
    const unsigned short scope_number = cxx_symbol_scope_id(lookup_state.scopes[0]);
    cxx_set_symbol_scope_id(symbol, scope_number);
    ccm_install_internal_symbol((int)symbol, scope_number + 1);
  }
  return symbol;
}
