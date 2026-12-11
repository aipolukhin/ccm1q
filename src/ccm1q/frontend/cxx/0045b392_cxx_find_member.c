/* 0045b392 cxx_find_member (READ: IDA. Resolves explicit base qualification, destructor names and overloaded operator tokens before class member lookup.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsTypeDescriptorCandidate *__cdecl complete_struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004864ef");
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsNominalRecordCandidate *class_record) __asm__("FUN_0042efbb");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int next_token() __asm__("FUN_0041a750");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_member_name_expression[] __asm__("s_invalid_member_name_expression_004a81ec");
extern int unget_token() __asm__("FUN_0041a869");
extern SdsNominalRecordCandidate *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsNominalRecordCandidate *derived_class, int *ambiguous_out, int *access_out) __asm__("FUN_0042f8bb");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_not_a_base_class_of[] __asm__("s_'%s'_not_a_base_class_of_'%s'_004a80a0");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern int __cdecl cxx_lookup_scope_name_with_unqualified_token(
    void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out);
extern void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00463880");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern SdsTypeHeaderCandidate cxx_operator_type __asm__("DAT_004bdbb0");
extern int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state) __asm__("FUN_0043ab51");
extern char identifier_text __asm__("DAT_004be4e0");
extern char identifier_text_second[] __asm__("DAT_004be4e1");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern int __cdecl cxx_lookup_unqualified_member(
    SdsNominalRecordCandidate *scope_class, SdsNominalRecordCandidate **member_out,
    SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode, int next_token_code);
SdsNominalRecordCandidate *__cdecl cxx_find_member(int member_token, SdsTypeHeaderCandidate *object_type, SdsTypeHeaderCandidate **path_out, int *access_out) __asm__("FUN_0045b392");

SdsNominalRecordCandidate *__cdecl cxx_find_member(
        int member_token,
        SdsTypeHeaderCandidate *object_type,
        SdsTypeHeaderCandidate **path_out,
        int *access_out)
{
  char *qualifier_name;
  char *lookup_class_name;
  int ambiguity;
  SdsNominalRecordCandidate *qualifier_path;
  int qualifier_access;
  SdsClassLookupState lookup_state;
  int saved_explicit_scope;
  SdsNominalRecordCandidate *lookup_class;
  SdsNominalRecordCandidate *selected_record;

  lookup_class = (SdsNominalRecordCandidate *)complete_struct_descriptor(object_type);
  lookup_state.depth = 0;
  cxx_push_class_scope(&lookup_state, lookup_class);
  qualifier_path = nullptr;
  cxx_explicit_scope = 0;
  cxx_lookup_pending = 0;
  qualifier_access = 0;
  /* Resolve an explicit base qualifier before looking for the member. */
  int unqualified_token = 0;
  if ( member_token == 57
    && cxx_lookup_scope_name_with_unqualified_token(&lookup_state, &member_token, 0,
                                                    &unqualified_token) )
  {
    if ( member_token != 57 )
    {
      member_token = next_token();
      if ( member_token != 118 && member_token != 41 || member_token == 41 && next_token() != 57 )
      {
        ccm_raw_template_message(str_invalid_member_name_expression);
        return nullptr;
      }
      if ( member_token == 41 )
        unget_token();
    }
    cxx_explicit_scope = 1;
    selected_record = lookup_state.scopes[lookup_state.depth - 1];
    if ( lookup_class != selected_record )
    {
      qualifier_path = cxx_resolve_accessible_base_path((int)selected_record, lookup_class, &ambiguity, &qualifier_access);
      if ( !qualifier_path )
      {
        lookup_class_name = cxx_class_name_text(lookup_class);
        qualifier_name = cxx_class_name_text(selected_record);
        report_error_with_two_texts(str_not_a_base_class_of, (int)qualifier_name, (int)lookup_class_name);
        return nullptr;
      }
      if ( ambiguity )
        cxx_report_ambiguous_lookup((int)lookup_class, (int)qualifier_path, (int)selected_record);
      lookup_class = selected_record;
    }
  }
  if ( member_token == 118 )
  {
    saved_explicit_scope = cxx_explicit_scope;
    cxx_parse_operator_name(&cxx_operator_symbol, &cxx_operator_type);
    cxx_explicit_scope = saved_explicit_scope;
  }
  else if ( member_token == 41 )
  {
    cxx_lookup_pending = cxx_parse_qualified_destructor_name(&member_token, &lookup_state);
    if ( !cxx_lookup_pending )
      return nullptr;
  }
  if ( member_token == 57 && cxx_lookup_pending )
  {
    identifier_text = 126;
    identifier_text_second[0] = 0;
    selected_record = cxx_find_nested_tag(lookup_class, 0);
    ambiguity = 0;
    *path_out = nullptr;
    *access_out = 0;
    cxx_append_identifier_component(lookup_state.scopes[lookup_state.depth - 1]->name_prefix_30);
  }
  else
  {
    /* The original reuses peek_token's stack word if the first base is ambiguous. */
    ambiguity = cxx_lookup_unqualified_member(lookup_class, &selected_record, path_out,
                                              access_out, 0, unqualified_token);
  }
  if ( ambiguity > 0 )
    cxx_report_ambiguous_lookup((int)lookup_class, (int)*path_out, 0);
  if ( !*path_out && qualifier_path )
    *path_out = (SdsTypeHeaderCandidate *)qualifier_path;
  if ( qualifier_access )
  {
    if ( *access_out != -1 )
      *access_out = qualifier_access;
  }
  return selected_record;
}
