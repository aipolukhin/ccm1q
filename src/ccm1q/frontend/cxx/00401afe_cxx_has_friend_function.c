/* 00401afe cxx_has_friend_function (READ: IDA. Saves the current token spelling, searches friend function declarations by qualified name, and restores the spelling.) */
#include "ccm1q_raw.h"
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_scope_prefix[] __asm__("DAT_004a1104");
extern char __cdecl cxx_append_identifier_component(char *Source) __asm__("FUN_0042eef0");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
int __cdecl cxx_has_friend_function(SdsNominalRecordCandidate *record_scan, SdsNominalRecordCandidate *granting_class) __asm__("FUN_00401afe");

int __cdecl cxx_has_friend_function(SdsNominalRecordCandidate *record_scan, SdsNominalRecordCandidate *granting_class)
{
  int found_friend;
  char *saved_identifier;
  SdsNominalRecordCandidate *function_symbol;
  SdsNominalRecordCandidate *member_record;

  saved_identifier = backend_save_operand_text(&identifier_text);
  function_symbol = record_scan;
  if ( cxx_current_class )
  {
    lib_strcpy(&identifier_text, record_scan->name_prefix_30);
  }
  else
  {
    lib_strcpy(&identifier_text, str_scope_prefix);
    cxx_append_identifier_component(function_symbol->name_prefix_30);
  }
  found_friend = 0;
  record_scan = granting_class;
  while ( 1 )
  {
    next_member_record(&record_scan, &record_scan);
    if ( !record_scan )
      break;
    member_record = record_scan;
    if ( record_scan->record_class_14 != 98 )
      break;
    if ( header_is_function(&record_scan->type_header_18) && (member_record->flags_06 & 2) != 0 && !lib_strcmp(member_record->name_prefix_30, &identifier_text) )
    {
      found_friend = 1;
      break;
    }
  }
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  return found_friend;
}
