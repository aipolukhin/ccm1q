/* 00433204 cxx_read_type_start (READ: IDA. Recognizes built-in and qualified type names during declaration lookahead. Updates the input token on the qualified path.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int next_token() __asm__("FUN_0041a750");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int cxx_lookahead_name_copied __asm__("DAT_004b7b34");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern SdsNominalRecordCandidate *__cdecl cxx_find_lookahead_type(int, SdsClassLookupState *) __asm__("FUN_004334b6");
extern int unget_token() __asm__("FUN_0041a869");
extern char cxx_builtin_type_tokens[9] __asm__("DAT_004a5a88");
int __cdecl cxx_read_type_start(int *token_in_out) __asm__("FUN_00433204");

int __cdecl cxx_read_type_start(int *token_in_out)
{
  int resolved_access;
  SdsClassLookupState scope_search;
  SdsTypeHeaderCandidate *base_path;
  SdsNominalRecordCandidate *class_record;
  int lookup_flags;

  lookup_flags = 0;
  cxx_copy_lookup_state(&scope_search, &cxx_class_depth);
  if ( *token_in_out == 53 )
  {
    *token_in_out = next_token();
    if ( *token_in_out != 57 )
      return 0;
    lookup_flags = 16;
    scope_search.depth = 0;
  }
  if ( *token_in_out == 57 )
  {
    int next_token_code;
    class_record = nullptr;
    while ( 1 )
    {
      if ( !cxx_lookahead_name_copied )
        copy_token_name();
      cxx_lookahead_name_copied = 0;
      if ( class_record )
      {
        if ( class_record->record_class_14 == 'c' || (class_record->flags_08 & 0x4000) != 0 )
          class_record = (SdsNominalRecordCandidate *)struct_descriptor(&class_record->type_header_18);
        cxx_find_member_in_class(class_record, &class_record, &base_path, &resolved_access, 2);
      }
      else
      {
        class_record = cxx_find_lookahead_type(lookup_flags, &scope_search);
      }
      if ( !class_record )
        return 0;
      next_token_code = next_token();
      if ( next_token_code != 53 )
        break;
      *token_in_out = next_token();
      if ( *token_in_out != 57 )
        break;
      if ( class_record->record_class_14 != 't' && class_record->record_class_14 != 'v' )
      {
        if ( class_record->record_class_14 != 'c' )
          break;
        if ( class_record->type_header_18.derivation_count )
          break;
        resolved_access = class_record->type_header_18.kind_qualifiers & 0xF;
        if ( resolved_access != 10 && resolved_access != 12 )
          break;
      }
    }
    if ( class_record->record_class_14 == 't'
      || class_record->record_class_14 == 'v'
      || class_record->record_class_14 == 'x'
      || class_record->record_class_14 == 'c' )
    {
      if ( next_token_code == 53 )
      {
        if ( *token_in_out != 7 )
        {
          unget_token();
          *token_in_out = 53;
        }
        return 0;
      }
      else
      {
        unget_token();
        return 1;
      }
    }
    else
    {
      return 0;
    }
  }
  else
  {
    for ( size_t token_index = 0; token_index < sizeof cxx_builtin_type_tokens; ++token_index )
    {
      if ( cxx_builtin_type_tokens[token_index] == *token_in_out )
        return 1;
    }
    return 0;
  }
}
