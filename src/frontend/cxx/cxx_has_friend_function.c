/* Saves the current token spelling, searches friend function declarations by qualified name, and restores the spelling. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_scope_prefix[];
extern char __cdecl cxx_append_identifier_component(char *Source);
extern SdsSymbol *cxx_current_class;
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
int __cdecl cxx_has_friend_function(SdsSymbol *record_scan, SdsSymbol *granting_class);

int __cdecl cxx_has_friend_function(SdsSymbol *record_scan, SdsSymbol *granting_class)
{
  int found_friend;
  char *saved_identifier;
  SdsSymbol *function_symbol;
  SdsSymbol *member_record;

  saved_identifier = backend_save_operand_text(&identifier_text);
  function_symbol = record_scan;
  if ( cxx_current_class )
  {
    lib_strcpy(&identifier_text, record_scan->name);
  }
  else
  {
    lib_strcpy(&identifier_text, str_scope_prefix);
    cxx_append_identifier_component(function_symbol->name);
  }
  found_friend = 0;
  record_scan = granting_class;
  while ( 1 )
  {
    next_member_record(&record_scan, &record_scan);
    if ( !record_scan )
      break;
    member_record = record_scan;
    if ( record_scan->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( header_is_function(&record_scan->type_header) && (member_record->member_function_flags & 2) != 0 && !lib_strcmp(member_record->name, &identifier_text) )
    {
      found_friend = 1;
      break;
    }
  }
  ccm_restore_diagnostic_text(&identifier_text, saved_identifier);
  return found_friend;
}
