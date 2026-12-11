/* 00480aa5 cxx_compile_synthesized_function (READ: IDA. Creates an optional temporary definition, prepares the global function context and compiles the generated body through its callback.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern SdsNominalRecordCandidate *current_function_symbol __asm__("DAT_004bd6a8");
extern SdsNominalRecordCandidate *cxx_function_record __asm__("DAT_004bdc18");
extern char __cdecl dofunc(SdsTypeHeaderCandidate *, int, int (__cdecl *)(int)) __asm__("FUN_00445424");
char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsNominalRecordCandidate *function_record, SdsDerivationEntryCandidate *formal_derivation, int (__cdecl *emit_body)(int)) __asm__("FUN_00480aa5");

char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsNominalRecordCandidate *function_record, SdsDerivationEntryCandidate *formal_derivation, int (__cdecl *emit_body)(int))
{
  SdsNominalRecordCandidate *temporary_symbol;
  SdsTypeHeaderCandidate function_type;
  SdsNominalRecordCandidate *definition_symbol;

  function_type.kind_qualifiers = 1;
  function_type.derivation_count = 1;
  function_type.derivation_table = formal_derivation;
  function_type.derivation_index = 0;
  if ( create_temporary_definition )
  {
    lib_strcpy(&identifier_text, function_record->name_prefix_30);
    definition_symbol = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol((_DWORD *)&temporary_symbol, &identifier_text, 82, 0);
    copy_words8((_DWORD *)&definition_symbol->type_header_18, (const _DWORD *)&function_type);
    *nominal_record_label_slot(definition_symbol) = *nominal_record_label_slot(function_record);
    function_record->flags_08 |= 8u;
    function_record = temporary_symbol;
  }
  if ( mark_definition )
    function_record->flags_08 |= 0x4000u;
  current_function_symbol = function_record;
  identifier_text = 0;
  cxx_function_record = nullptr;
  return dofunc(&function_type, 66, emit_body);
}
