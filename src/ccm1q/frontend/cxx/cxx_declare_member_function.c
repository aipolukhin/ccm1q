/* Declares a member or friend function, handles constructor, destructor and conversion forms, records virtual overrides, and saves an inline or synthesized body. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol *cxx_current_class;
extern SdsClassLookupState name_lookup_cache;
extern int cxx_explicit_scope;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_constructor_destructor_cannot_be[];
extern char str_destructor_cannot_be_declared_wi[];
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern char identifier_text;
extern char identifier_text_second;
extern char str_constructor_cannot_be_virtual[];
extern char str_constructor_has_argument_of_its_o[];
extern int __cdecl plain_tagged_type(unsigned char *);
extern int cxx_lookup_pending;
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern char str_tag_name_mismatch_for_destructor[];
extern char str_conversion_function_cannot_have_a[];
extern SdsTypeHeader cxx_operator_type;
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern int __cdecl set_derivation_at(int, int, int, int);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl set_derivation(int, int, int, int);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int cxx_operator_symbol;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);
extern int __cdecl report_format_0x12(char *Format, int);
extern char str_function_hides_type_name[];
extern int cxx_scope_qualifier;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char str_conversion_function_cannot_have_r[];
extern char str_constructor_destructor_cannot_be_2[];
extern char str_operator_new_delete_cannot_be_vi[];
extern char __cdecl cxx_operator_declaration(SdsSymbol *, int, SdsTypeHeader *);
extern void __cdecl cxx_merge_function_defaults(SdsSymbol *owning_class, SdsTypeHeader *type_header);
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *lookup_class, SdsTypeHeader *requested_type);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_friend_member_function_not_d[];
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_global_friend_prefix[];
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern char str_parameter_list_not_sufficiently_d[];
extern int __cdecl parameters_assignable(SdsSymbol *cursor, SdsSymbol *start, int);
extern char str_function_differs_only_in_return_t[];
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *first_type, SdsTypeHeader *second_type, int comparison_flags, int reserved);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_function_member_already_def[];
extern void __cdecl cxx_declare_nested_type(SdsTypeHeader *type_header, int declaration_mode);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char str_special_member_delimiter[];
extern char str_destructor_delimiter[];
extern int __cdecl cxx_get_inherited_virtual_slot(SdsSymbol *, SdsTypeHeader *);
extern int cxx_base_classes;
extern int __cdecl cxx_scan_virtual_overrides(SdsSymbol *, SdsTypeHeader *, int *, SdsSymbol **, int *);
extern int peek_token();
extern int next_token();
extern char str_pure_specifier_used_for_nonvirtu[];
extern char str_invalid_pure_virtual_specifier[];
extern char *copy_number_token_text();
extern char str_pure_specifier_zero[];
extern char str_friend_function_redefined[];
extern SdsNameListBlock *cxx_pending_names_count[17];
extern SdsTokenReplay *token_replay_list;
extern SdsTokenReplay *token_recording_stream;
extern SdsTokenReplay cxx_inline_recording_stream;
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern int home_frames_off;
extern char *copy_token_name();
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending);
extern SdsNameListBlock *cxx_pending_names;
extern char str_member_function_for_local_class_m[];
extern const unsigned short *scope_stack_top;
extern SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code);
int __cdecl cxx_declare_member_function(char specifier_code, char mark_special_member, SdsTypeHeader *function_type, int declaration_kind, int access_bits, char read_inline_tokens);

int __cdecl cxx_declare_member_function(char specifier_code, char mark_special_member, SdsTypeHeader *function_type, int declaration_kind, int access_bits, char read_inline_tokens)
{
  unsigned int return_type_referent;
  unsigned int return_type_payload;
  SdsTypeDescriptor *return_type_descriptor;
  SdsSymbol *new_formals;
  SdsSymbol *old_formals;
  int work_count;
  SdsSymbol *declaration_scope;
  SdsNameListBlock **inline_body_head;
  SdsClassLookupState saved_class_lookup;
  SdsSymbol *visited_bases[64];
  int next_code;
  SdsSymbol *record_cursor;
  SdsTypeHeader rebuilt_function_type;
  SdsSymbol *record_view;
  char friend_name[256];
  int brace_depth;
  int override_flags;
  int declaration_bits;
  SdsTypeHeader conversion_type_copy;
  char *stored_name;

  declaration_bits = 0;
  declaration_scope = cxx_current_class;
  if ( specifier_code == 115 )
  {
    if ( cxx_explicit_scope && name_lookup_cache.depth )
      declaration_scope = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
    else
      declaration_scope = 0;
  }
  if ( declaration_kind )
  {
    if ( declaration_scope && !lib_strcmp(&identifier_text, declaration_scope->name) )
    {
      record_cursor = (SdsSymbol *)ccm_function_descriptor(function_type);
      record_view = *next_parameter_record(&record_cursor, &record_cursor);
      if ( record_view->record_class != SDS_SYMBOL_FORMAL_END && (record_view->type_header.kind_qualifiers & 0xC0) != 0 )
        ccm_raw_template_message(str_constructor_destructor_cannot_be);
      if ( declaration_kind != 1 || specifier_code == 115 && cxx_lookup_pending )
      {
        function_type->kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
        if ( cxx_count_function_parameters(&work_count, function_type, 8u) > 1 )
          ccm_raw_template_message(str_destructor_cannot_be_declared_wi);
        declaration_bits = 0x80000;
        identifier_text = 126;
        identifier_text_second = 0;
      }
      else
      {
        if ( specifier_code == 126 )
        {
          ccm_raw_template_message(str_constructor_cannot_be_virtual);
          specifier_code = 0;
        }
        if ( record_view->record_class != SDS_SYMBOL_FORMAL_END )
        {
          while ( 1 )
          {
            record_view = *next_parameter_record(&record_cursor, &record_cursor);
            if ( record_view->record_class == SDS_SYMBOL_FORMAL_END )
              break;
            if ( plain_tagged_type(&record_view->type_header.kind_qualifiers)
              && (SdsSymbol *)ccm_function_descriptor(&record_view->type_header) == cxx_current_class )
            {
              ccm_raw_template_message(str_constructor_has_argument_of_its_o);
              break;
            }
          }
        }
        declaration_bits = 0x40000;
        identifier_text = 0;
      }
      if ( specifier_code != 115 )
        cxx_current_class->flags |= 0x400u;
    }
    else
    {
      cxx_copy_lookup_state(&saved_class_lookup, &cxx_class_depth);
      if ( declaration_kind == 2 )
      {
        ccm_raw_template_message(str_tag_name_mismatch_for_destructor);
      }
      else if ( cxx_scope_qualifier )
      {
        if ( !cxx_operator_symbol )
        {
          declaration_bits = 0x100000;
          if ( cxx_count_function_parameters(&work_count, function_type, 8u) )
            ccm_raw_template_message(str_conversion_function_cannot_have_a);
          work_count = (unsigned char)cxx_operator_type.derivation_count;
          if ( cxx_operator_type.derivation_count || (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC )
          {
            if ( (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC )
              ++work_count;
            copy_type_derivations(function_type, (int)&rebuilt_function_type, work_count);
            copy_words8((unsigned int *)&conversion_type_copy, (const unsigned int *)&cxx_operator_type);
            work_count = 1;
            while ( conversion_type_copy.derivation_count )
            {
              int return_derivation = ccm_derivation_kind(&conversion_type_copy);
              if ( return_derivation == 2 || (return_derivation & 0x10) != 0 )
              {
                return_type_referent = ccm_function_descriptor(&conversion_type_copy);
                set_derivation_at((int)&rebuilt_function_type, work_count, return_derivation, return_type_referent);
              }
              else
              {
                return_type_payload = ccm_header_mode_word(&conversion_type_copy);
                set_derivation((int)&rebuilt_function_type, work_count, return_derivation, return_type_payload);
              }
              ccm_header_base_step(&conversion_type_copy, &conversion_type_copy);
              ++rebuilt_function_type.derivation_count;
              ++work_count;
            }
            if ( (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (cxx_operator_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC )
            {
              return_type_descriptor = struct_descriptor(&conversion_type_copy);
              set_derivation_at((int)&rebuilt_function_type, rebuilt_function_type.derivation_count, 0, (int)return_type_descriptor);
            }
            rebuilt_function_type.kind_qualifiers = cxx_operator_type.kind_qualifiers;
            copy_words8((unsigned int *)function_type, (const unsigned int *)&rebuilt_function_type);
          }
          else
          {
            function_type->kind_qualifiers = cxx_operator_type.kind_qualifiers;
          }
        }
      }
      else if ( specifier_code != 115 )
      {
        SdsTypeHeader *type_path;
        record_cursor = cxx_find_in_lookup_scopes(&type_path, &work_count, &work_count, &saved_class_lookup, 0);
        if ( record_cursor )
        {
          if ( saved_class_lookup.depth != cxx_class_depth.depth && record_cursor->record_class == SDS_SYMBOL_TYPEDEF )
            report_format_0x12(str_function_hides_type_name, (int)&identifier_text);
        }
      }
    }
  }
  else
  {
    if ( cxx_scope_qualifier && !cxx_operator_symbol )
      ccm_raw_template_message(str_conversion_function_cannot_have_r);
    if ( specifier_code == 89 && !lib_strcmp(&identifier_text, cxx_current_class->name) )
      ccm_raw_template_message(str_constructor_destructor_cannot_be_2);
  }
  if ( cxx_scope_qualifier )
  {
    declaration_bits |= 0x200000u;
    if ( specifier_code != 115 && (cxx_operator_symbol == 117 || cxx_operator_symbol == 114) )
    {
      if ( specifier_code == 126 )
        ccm_raw_template_message(str_operator_new_delete_cannot_be_vi);
      specifier_code = 89;
    }
    cxx_operator_declaration(declaration_scope, specifier_code, function_type);
    cxx_merge_function_defaults(declaration_scope, function_type);
  }
  override_flags = 0;
  work_count = 0;
  next_code = TOKEN_NONE;
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  if ( specifier_code == 115 )
  {
    declaration_bits = 0x20000;
    if ( declaration_scope )
    {
      record_cursor = cxx_find_matching_member_function(declaration_scope, function_type);
      if ( !identifier_text || identifier_text == 126 )
        cxx_append_identifier_component(declaration_scope->name);
      cxx_prefix_scope_to_identifier(&name_lookup_cache);
      if ( !record_cursor )
        report_error_with_text(str_friend_member_function_not_d, (int)&identifier_text);
      record_cursor = cxx_find_matching_member_function(cxx_current_class, function_type);
    }
    else
    {
      record_cursor = find_symbol_of_type(0x10u, function_type);
      lib_strcpy(friend_name, &identifier_text);
      lib_strcpy(&identifier_text, str_global_friend_prefix);
      cxx_append_identifier_component(friend_name);
    }
    if ( record_cursor && !types_assignable(function_type, &record_cursor->type_header.kind_qualifiers, 1) )
      cxx_report_overload_mismatch(function_type, &record_cursor->type_header);
    if ( !declaration_scope || !record_cursor )
      ccm_create_internal_symbol((unsigned int *)&record_cursor, &identifier_text, SDS_SYMBOL_MEMBER, 0);
    goto finish_member_record;
  }
  record_cursor = cxx_find_matching_member_function(cxx_current_class, function_type);
  if ( record_cursor )
  {
    if ( !types_assignable(function_type, &record_cursor->type_header.kind_qualifiers, 1)
      && header_is_function(function_type)
      && header_is_function(&record_cursor->type_header) )
    {
      old_formals = (SdsSymbol *)ccm_function_descriptor(&record_cursor->type_header);
      new_formals = (SdsSymbol *)ccm_function_descriptor(function_type);
      if ( !parameters_assignable(new_formals, old_formals, 9) )
      {
        ccm_raw_template_message(str_parameter_list_not_sufficiently_d);
        goto check_member_declaration;
      }
      if ( cxx_compare_function_types(function_type, &record_cursor->type_header, 8, 0) )
      {
        ccm_raw_template_message(str_function_differs_only_in_return_t);
        goto check_member_declaration;
      }
    }
    report_error_with_text(str_function_member_already_def, (int)&identifier_text);
  }
check_member_declaration:
  cxx_declare_nested_type(function_type, 1);
  if ( (declaration_bits & 0xC0000) != 0 )
  {
    lib_strcat(&identifier_text, str_special_member_delimiter);
    if ( (declaration_bits & 0x80000) != 0 )
      lib_strcat(&identifier_text, str_destructor_delimiter);
    cxx_append_identifier_component(declaration_scope->name);
  }
  ccm_create_internal_symbol((unsigned int *)&record_cursor, &identifier_text, SDS_SYMBOL_MEMBER, 0);
  if ( (declaration_bits & 0xC0000) != 0 )
  {
    stored_name = record_cursor->name;
    if ( (declaration_bits & 0x40000) != 0 )
    {
      *stored_name = 0;
      identifier_text = *stored_name;
    }
    else
    {
      stored_name[1] = 0;
      identifier_text_second = stored_name[1];
    }
  }
finish_member_record:
  record_view = record_cursor;
  copy_words8((unsigned int *)&record_cursor->type_header, (const unsigned int *)function_type);
  if ( access_bits )
    record_view->flags |= access_bits;
  if ( mark_special_member )
    record_view->flags |= 0x4000u;
  if ( specifier_code == 89 )
  {
    record_view->flags |= 0x2000000u;
  }
  else if ( specifier_code != 115 )
  {
    if ( cxx_scan_virtual_overrides(cxx_current_class, function_type, &override_flags, visited_bases, &work_count) )
    {
      work_count = cxx_get_inherited_virtual_slot(cxx_current_class, function_type);
      if ( work_count == -1 )
        work_count = cxx_base_classes++;
      declaration_bits |= work_count | 0x10000;
      if ( (override_flags & 1) != 0 )
        cxx_current_class->flags |= 0x20u;
      if ( (override_flags & 2) != 0 )
        declaration_bits |= 0x800000u;
    }
    else if ( specifier_code == 126 )
    {
      declaration_bits |= 0x10000u;
      declaration_bits |= cxx_base_classes++;
    }
    if ( read_inline_tokens )
    {
      next_code = peek_token();
      if ( next_code == TOKEN_ASSIGN )
      {
        next_token();
        if ( next_token() == TOKEN_NUMBER_TEXT && (copy_number_token_text(), !lib_strcmp(str_pure_specifier_zero, &identifier_text)) )
        {
          if ( (declaration_bits & 0x10000) != 0 )
          {
            declaration_bits |= 0x400000u;
            cxx_current_class->flags |= 0x8000u;
          }
          else
          {
            ccm_raw_template_message(str_pure_specifier_used_for_nonvirtu);
          }
        }
        else
        {
          ccm_raw_template_message(str_invalid_pure_virtual_specifier);
        }
      }
    }
  }
  record_cursor->payload = declaration_bits;
  if ( read_inline_tokens )
  {
    if ( next_code != TOKEN_ASSIGN && ((next_code = peek_token(), next_code == TOKEN_LEFT_BRACE) || next_code == TOKEN_COLON) )
    {
      if ( specifier_code == 115 && (record_cursor->flags & 0x4000000) != 0 )
        report_error_with_text(str_friend_function_redefined, (int)&identifier_text);
      record_cursor->flags |= 0x4004000u;
      inline_body_head = &cxx_pending_names_count[cxx_class_depth.depth];
      if ( token_replay_list )
      {
        record_cursor = (SdsSymbol *)token_replay_list->current;
      }
      else
      {
        if ( !token_recording_stream )
        {
          token_recording_stream = &cxx_inline_recording_stream;
          if ( !*inline_body_head )
            initialize_token_replay(token_recording_stream);
        }
        record_cursor = (SdsSymbol *)token_recording_stream->last;
      }
      if ( !home_frames_off )
        append_symbol_to_block_list(record_cursor, inline_body_head);
      brace_depth = 0;
      while ( 1 )
      {
        next_code = next_token();
        if ( next_code == TOKEN_END_OF_FILE )
          break;
        if ( next_code == TOKEN_RIGHT_BRACE && !--brace_depth )
          break;
        if ( next_code == TOKEN_LEFT_BRACE )
          ++brace_depth;
        if ( next_code == TOKEN_IDENTIFIER )
        {
          copy_token_name();
          cxx_record_pending_name(&cxx_pending_names);
        }
      }
      if ( *inline_body_head )
        token_recording_stream = 0;
      return 1;
    }
    else
    {
      if ( scope_stack_top[1] && specifier_code != 115 )
        ccm_raw_template_message(str_member_function_for_local_class_m);
      return 0;
    }
  }
  else
  {
    record_cursor->flags |= 0x4004000u;
    inline_body_head = &cxx_pending_names_count[cxx_class_depth.depth];
    if ( !token_recording_stream )
    {
      token_recording_stream = &cxx_inline_recording_stream;
      if ( !*inline_body_head )
        initialize_token_replay(token_recording_stream);
    }
    record_cursor = (SdsSymbol *)token_recording_stream->last;
    if ( !home_frames_off )
      append_symbol_to_block_list(record_cursor, inline_body_head);
    brace_depth = 0;
    record_scanned_token(token_recording_stream, 39);
    record_scanned_token(token_recording_stream, 40);
    if ( *inline_body_head )
      token_recording_stream = 0;
    return 1;
  }
}
