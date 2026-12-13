/* Resolves explicit base qualification, destructor names and overloaded operator tokens before class member lookup. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern void *__cdecl cxx_push_class_scope(void *lookup_state, SdsSymbol *class_record);
extern int cxx_explicit_scope;
extern int cxx_lookup_pending;
extern int next_token();
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_member_name_expression[];
extern int unget_token();
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int requested_base, SdsSymbol *derived_class, int *ambiguous_out, int *access_out);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_not_a_base_class_of[];
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern int __cdecl cxx_lookup_scope_name_with_unqualified_token(
    void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out);
extern void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeader *type_header);
extern int cxx_operator_symbol;
extern SdsTypeHeader cxx_operator_type;
extern int __cdecl cxx_parse_qualified_destructor_name(int *token_out, SdsClassLookupState *lookup_state);
extern char identifier_text;
extern char identifier_text_second[];
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern int __cdecl cxx_lookup_unqualified_member(
    SdsSymbol *scope_class, SdsSymbol **member_out,
    SdsTypeHeader **path_out, int *access_out, char lookup_mode, int next_token_code);
SdsSymbol *__cdecl cxx_find_member(int member_token, SdsTypeHeader *object_type, SdsTypeHeader **path_out, int *access_out);

SdsSymbol *__cdecl cxx_find_member(
        int member_token,
        SdsTypeHeader *object_type,
        SdsTypeHeader **path_out,
        int *access_out)
{
  char *qualifier_name;
  char *lookup_class_name;
  int ambiguity;
  SdsSymbol *qualifier_path;
  int qualifier_access;
  SdsClassLookupState lookup_state;
  int saved_explicit_scope;
  SdsSymbol *lookup_class;
  SdsSymbol *selected_record;

  lookup_class = (SdsSymbol *)complete_struct_descriptor(object_type);
  lookup_state.depth = 0;
  cxx_push_class_scope(&lookup_state, lookup_class);
  qualifier_path = 0;
  cxx_explicit_scope = 0;
  cxx_lookup_pending = 0;
  qualifier_access = 0;
  /* Resolve an explicit base qualifier before looking for the member. */
  int unqualified_token = 0;
  if ( member_token == TOKEN_IDENTIFIER
    && cxx_lookup_scope_name_with_unqualified_token(&lookup_state, &member_token, 0,
                                                    &unqualified_token) )
  {
    if ( member_token != TOKEN_IDENTIFIER )
    {
      member_token = next_token();
      if ( member_token != TOKEN_KEYWORD_OPERATOR && member_token != TOKEN_TILDE || member_token == TOKEN_TILDE && next_token() != TOKEN_IDENTIFIER )
      {
        ccm_raw_template_message(str_invalid_member_name_expression);
        return 0;
      }
      if ( member_token == TOKEN_TILDE )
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
        return 0;
      }
      if ( ambiguity )
        cxx_report_ambiguous_lookup((int)lookup_class, (int)qualifier_path, (int)selected_record);
      lookup_class = selected_record;
    }
  }
  if ( member_token == TOKEN_KEYWORD_OPERATOR )
  {
    saved_explicit_scope = cxx_explicit_scope;
    cxx_parse_operator_name(&cxx_operator_symbol, &cxx_operator_type);
    cxx_explicit_scope = saved_explicit_scope;
  }
  else if ( member_token == TOKEN_TILDE )
  {
    cxx_lookup_pending = cxx_parse_qualified_destructor_name(&member_token, &lookup_state);
    if ( !cxx_lookup_pending )
      return 0;
  }
  if ( member_token == TOKEN_IDENTIFIER && cxx_lookup_pending )
  {
    identifier_text = 126;
    identifier_text_second[0] = 0;
    selected_record = cxx_find_nested_tag(lookup_class, 0);
    ambiguity = 0;
    *path_out = 0;
    *access_out = 0;
    cxx_append_identifier_component(lookup_state.scopes[lookup_state.depth - 1]->name);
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
    *path_out = (SdsTypeHeader *)qualifier_path;
  if ( qualifier_access )
  {
    if ( *access_out != -1 )
      *access_out = qualifier_access;
  }
  return selected_record;
}
