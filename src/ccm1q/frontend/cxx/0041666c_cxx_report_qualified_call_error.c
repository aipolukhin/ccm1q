/* 0041666c cxx_report_qualified_call_error (READ: IDA. Qualifies the reported function name against its declaring scope and emits the formatted call diagnostic.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char identifier_text_second[] __asm__("DAT_004be4e1");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope) __asm__("FUN_0042f21e");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
char __cdecl cxx_report_qualified_call_error(SdsNominalRecordCandidate *callee_record, char *message_format, SdsTypeHeaderCandidate *object_type) __asm__("FUN_0041666c");

char __cdecl cxx_report_qualified_call_error(SdsNominalRecordCandidate *callee_record, char *message_format, SdsTypeHeaderCandidate *object_type)
{
  SdsTypeDescriptorCandidate *receiver_class;
  SdsClassLookupState lookup_state;
  SdsTypeHeaderCandidate receiver_class_type;

  lib_strcpy(&identifier_text, callee_record->name_prefix_30);
  if ( callee_record->record_class_14 == 'b' && (object_type || name_lookup_cache.depth) )
  {
    if ( object_type )
    {
      ccm_header_base_step(object_type, &receiver_class_type);
      lookup_state.depth = 0;
      receiver_class = struct_descriptor(&receiver_class_type);
      cxx_push_class_scope(&lookup_state, (SdsNominalRecordCandidate *)receiver_class);
    }
    else
    {
      cxx_copy_lookup_state(&lookup_state, &name_lookup_cache);
    }
    if ( !identifier_text || identifier_text == 126 && !identifier_text_second[0] )
      cxx_append_identifier_component(lookup_state.scopes[lookup_state.depth - 1]->name_prefix_30);
    cxx_prefix_scope_to_identifier(&lookup_state);
  }
  return report_error_with_text(message_format, (int)&identifier_text);
}
