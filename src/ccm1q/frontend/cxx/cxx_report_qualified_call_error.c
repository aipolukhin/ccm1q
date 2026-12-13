/* Qualifies the reported function name against its declaring scope and emits the formatted call diagnostic. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState name_lookup_cache;
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char identifier_text_second[];
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);
extern char __cdecl report_error_with_text(char *Format, int);
char __cdecl cxx_report_qualified_call_error(SdsSymbol *callee_record, char *message_format, SdsTypeHeader *object_type);

char __cdecl cxx_report_qualified_call_error(SdsSymbol *callee_record, char *message_format, SdsTypeHeader *object_type)
{
  SdsTypeDescriptor *receiver_class;
  SdsClassLookupState lookup_state;
  SdsTypeHeader receiver_class_type;

  lib_strcpy(&identifier_text, callee_record->name);
  if ( callee_record->record_class == SDS_SYMBOL_MEMBER && (object_type || name_lookup_cache.depth) )
  {
    if ( object_type )
    {
      ccm_header_base_step(object_type, &receiver_class_type);
      lookup_state.depth = 0;
      receiver_class = struct_descriptor(&receiver_class_type);
      cxx_push_class_scope(&lookup_state, (SdsSymbol *)receiver_class);
    }
    else
    {
      cxx_copy_lookup_state(&lookup_state, &name_lookup_cache);
    }
    if ( !identifier_text || identifier_text == 126 && !identifier_text_second[0] )
      cxx_append_identifier_component(lookup_state.scopes[lookup_state.depth - 1]->name);
    cxx_prefix_scope_to_identifier(&lookup_state);
  }
  return report_error_with_text(message_format, (int)&identifier_text);
}
