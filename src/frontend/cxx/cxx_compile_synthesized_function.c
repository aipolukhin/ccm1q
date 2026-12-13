/* Creates an optional temporary definition, prepares the global function context and compiles the generated body through its callback. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsSymbol *current_function_symbol;
extern SdsSymbol *cxx_function_record;
extern char __cdecl dofunc(SdsTypeHeader *, int, int (__cdecl *)(int));
char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsSymbol *function_record, SdsDerivationEntry *formal_derivation, int (__cdecl *emit_body)(int));

char __cdecl cxx_compile_synthesized_function(int create_temporary_definition, int mark_definition, SdsSymbol *function_record, SdsDerivationEntry *formal_derivation, int (__cdecl *emit_body)(int))
{
  SdsSymbol *temporary_symbol;
  SdsTypeHeader function_type;
  SdsSymbol *definition_symbol;

  function_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
  function_type.derivation_count = 1;
  function_type.derivation_table = formal_derivation;
  function_type.derivation_index = 0;
  if ( create_temporary_definition )
  {
    lib_strcpy(&identifier_text, function_record->name);
    definition_symbol = (SdsSymbol *)*ccm_create_internal_symbol((unsigned int *)&temporary_symbol, &identifier_text, 82, 0);
    copy_words8((unsigned int *)&definition_symbol->type_header, (const unsigned int *)&function_type);
    *nominal_record_label_slot(definition_symbol) = *nominal_record_label_slot(function_record);
    function_record->flags |= 8u;
    function_record = temporary_symbol;
  }
  if ( mark_definition )
    function_record->flags |= 0x4000u;
  current_function_symbol = function_record;
  identifier_text = 0;
  cxx_function_record = 0;
  return dofunc(&function_type, 66, emit_body);
}
