/* 0042a0e1 cxx_lookup_scope_name (READ: IDA. Consumes class qualifiers before ::, resolving each name through the active scope list, base classes and access checks.) */
#include "ccm1q_raw.h"
extern int peek_token() __asm__("FUN_0041a8b7");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **, SdsTypeHeaderCandidate **, int *, char) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int) __asm__("FUN_0042bd75");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *a1, int a2, SdsNominalRecordCandidate *a3, SdsTypeHeaderCandidate *a4, int a5, SdsTypeHeaderCandidate *source, int a7) __asm__("FUN_00401411");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **, int *, int *, void *, char) __asm__("FUN_00431460");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_type_name_before[] __asm__("s_invalid_type_name_'%s'_before_::_004a5418");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern void *__cdecl cxx_push_class_scope(void *, SdsNominalRecordCandidate *) __asm__("FUN_0042efbb");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_maximum_number_of_class_qualifie[] __asm__("s_maximum_number_of_class_qualifie_004a53a8");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int unget_token() __asm__("FUN_0041a869");
int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags) __asm__("FUN_0042a0e1");

int __cdecl cxx_lookup_scope_name_with_unqualified_token(void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out);

int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags)
{
  int unqualified_token;
  return cxx_lookup_scope_name_with_unqualified_token(lookup_state, token_out, lookup_flags, &unqualified_token);
}

int __cdecl cxx_lookup_scope_name_with_unqualified_token(void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out)
{
  int lookup_status;
  int inherited_access;
  _DWORD local_lookup_state[17];
  int following_token;
  SdsTypeHeaderCandidate *lookup_path;
  SdsNominalRecordCandidate *scope_record;
  SdsTypeHeaderCandidate *member_path;
  SdsNominalRecordCandidate *found_member;

  *token_out = 57;
  *unqualified_token_out = 0;
  int initial_lookahead = peek_token();
  if ( initial_lookahead != 53 )
  {
    *unqualified_token_out = initial_lookahead;
    return 0;
  }
  scope_record = nullptr;
  while ( 1 )
  {
    *token_out = next_token();
    following_token = next_token();
    if ( scope_record )
    {
      lookup_status = cxx_find_member_in_class(scope_record, &found_member, &member_path, &inherited_access, 1);
      if ( lookup_status > 0 )
        cxx_report_ambiguous_lookup((int)scope_record, (int)member_path, 0);
      if ( found_member )
        cxx_check_member_access(found_member, 1, scope_record, member_path, inherited_access, nullptr, 0);
      scope_record = found_member;
    }
    else
    {
      cxx_copy_lookup_state(local_lookup_state, lookup_state);
      if ( LOWORD(local_lookup_state[0]) )
      {
        scope_record = cxx_find_in_lookup_scopes(&lookup_path, &lookup_status, &inherited_access, local_lookup_state, lookup_flags | 2);
        if ( scope_record )
        {
          if ( !LOWORD(local_lookup_state[0]) )
          {
            if ( scope_record->record_class_14 != 'c'
              && scope_record->record_class_14 != 't'
              && scope_record->record_class_14 != 'v'
              && scope_record->record_class_14 != 'x' )
            {
              scope_record = nullptr;
            }
          }
        }
        if ( lookup_status > 0 )
          cxx_report_ambiguous_lookup(local_lookup_state[SLOWORD(local_lookup_state[0])], (int)lookup_path, 0);
        if ( scope_record && LOWORD(local_lookup_state[0]) )
          cxx_check_member_access(scope_record, 0, (SdsNominalRecordCandidate *)local_lookup_state[SLOWORD(local_lookup_state[0])], lookup_path, inherited_access, nullptr, 0);
      }
      if ( !scope_record )
      {
        LOWORD(local_lookup_state[0]) = 0;
        scope_record = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_flags | 1);
      }
    }
    if ( !scope_record
      || (scope_record->record_class_14 != 't'
          && scope_record->record_class_14 != 'v'
          && (scope_record->record_class_14 != 'c'
              || scope_record->type_header_18.derivation_count
              || ((lookup_status = scope_record->type_header_18.kind_qualifiers & 0xF), lookup_status != 10 && lookup_status != 12))) )
    {
      report_error_with_text(str_invalid_type_name_before, (int)&identifier_text);
      return 0;
    }
    if ( scope_record->record_class_14 == 'c' || (scope_record->flags_08 & 0x4000) != 0 )
    {
      scope_record = (SdsNominalRecordCandidate *)struct_descriptor(&scope_record->type_header_18);
      cxx_push_class_scope(local_lookup_state, scope_record);
    }
    else
    {
      if ( !*(_DWORD *)&scope_record->flags_04 && scope_record->type_header_18.kind_qualifiers )
        scope_record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&scope_record->type_header_18);
      if ( SLOWORD(local_lookup_state[0]) == 16 )
      {
        ccm_raw_template_message(str_maximum_number_of_class_qualifie);
        LOWORD(local_lookup_state[0]) = 15;
      }
      local_lookup_state[SLOWORD(local_lookup_state[0]) + 1] = (_DWORD)scope_record;
      ++LOWORD(local_lookup_state[0]);
    }
    if ( following_token != 57 )
      break;
    copy_token_name();
    *token_out = 57;
    if ( peek_token() != 53 )
      goto save_lookup_state;
  }
  unget_token();
save_lookup_state:
  cxx_copy_lookup_state(lookup_state, local_lookup_state);
  return 1;
}
