/* 0041c061 cxx_declare_member_function (READ: IDA. Declares a member or friend function, handles constructor, destructor and conversion forms, records virtual overrides, and saves an inline or synthesized body.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_constructor_destructor_cannot_be[] __asm__("s_constructor/destructor_cannot_be_004a4168");
extern char str_destructor_cannot_be_declared_wi[] __asm__("s_destructor_cannot_be_declared_wi_004a41b8");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern char identifier_text __asm__("DAT_004be4e0");
extern char identifier_text_second __asm__("DAT_004be4e1");
extern char str_constructor_cannot_be_virtual[] __asm__("s_constructor_cannot_be_virtual_004a4198");
extern char str_constructor_has_argument_of_its_o[] __asm__("s_constructor_has_argument_of_its_o_004a4088");
extern BOOL __cdecl plain_tagged_type(_BYTE *) __asm__("FUN_0042f5ed");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern char str_tag_name_mismatch_for_destructor[] __asm__("s_tag_name_mismatch_for_destructor_004a41e8");
extern char str_conversion_function_cannot_have_a[] __asm__("s_conversion_function_cannot_have_a_004a5348");
extern SdsTypeHeaderCandidate cxx_operator_type __asm__("DAT_004bdbb0");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern char str_function_hides_type_name[] __asm__("s_function_hides_type_name_'%s'_004a420c");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_conversion_function_cannot_have_r[] __asm__("s_conversion_function_cannot_have_r_004a5378");
extern char str_constructor_destructor_cannot_be_004a422c[] __asm__("s_constructor/destructor_cannot_be_004a422c");
extern char str_operator_new_delete_cannot_be_vi[] __asm__("s_operator_new/delete_cannot_be_vi_004a4254");
extern char __cdecl cxx_operator_declaration(SdsNominalRecordCandidate *, int, SdsTypeHeaderCandidate *) __asm__("FUN_00463a95");
extern void __cdecl cxx_merge_function_defaults(SdsNominalRecordCandidate *owning_class, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042b786");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *lookup_class, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_00430aa8");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *) __asm__("FUN_0042f21e");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_friend_member_function_not_d[] __asm__("s_friend_member_function_'%s'_not_d_004a4280");
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *) __asm__("FUN_004307e1");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_global_friend_prefix[] __asm__("DAT_004a427c");
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042bce0");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern char str_parameter_list_not_sufficiently_d[] __asm__("s_parameter_list_not_sufficiently_d_004a52f0");
extern BOOL __cdecl parameters_assignable(SdsNominalRecordCandidate *cursor, SdsNominalRecordCandidate *start, int) __asm__("FUN_00487704");
extern char str_function_differs_only_in_return_t[] __asm__("s_function_differs_only_in_return_t_004a5320");
extern int __cdecl cxx_compare_function_types(SdsTypeHeaderCandidate *first_type, SdsTypeHeaderCandidate *second_type, int comparison_flags, int reserved) __asm__("FUN_004304c4");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_function_member_already_def[] __asm__("s_function_member_'%s'_already_def_004a4050");
extern void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *type_header, int declaration_mode) __asm__("FUN_0041ceb1");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char str_special_member_delimiter[] __asm__("DAT_004a42a8");
extern char str_destructor_delimiter[] __asm__("DAT_004a42ac");
extern int __cdecl cxx_get_inherited_virtual_slot(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0048ccc2");
extern int cxx_base_classes __asm__("DAT_004bcc78");
extern BOOL __cdecl cxx_scan_virtual_overrides(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *, int *, SdsNominalRecordCandidate **, int *) __asm__("FUN_0048ca58");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int next_token() __asm__("FUN_0041a750");
extern char str_pure_specifier_used_for_nonvirtu[] __asm__("s_pure_specifier_used_for_nonvirtu_004a42d4");
extern char str_invalid_pure_virtual_specifier[] __asm__("s_invalid_pure_virtual_specifier_004a42b4");
extern char *copy_number_token_text() __asm__("FUN_0041a9bd");
extern char str_pure_specifier_zero[] __asm__("DAT_004a42b0");
extern char str_friend_function_redefined[] __asm__("s_friend_function_'%s'_redefined_004a4300");
extern SdsNameListBlock *cxx_pending_names_count[17] __asm__("DAT_004bcc8c");
extern SdsTokenReplay *token_replay_list __asm__("DAT_004bdc2c");
extern SdsTokenReplay *token_recording_stream __asm__("DAT_004bdc28");
extern SdsTokenReplay cxx_inline_recording_stream __asm__("DAT_004b74a8");
extern SdsTokenReplay *__cdecl initialize_token_replay(SdsTokenReplay *stream) __asm__("FUN_004337b3");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern int home_frames_off __asm__("DAT_004be754");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **pending) __asm__("FUN_00431d90");
extern SdsNameListBlock *cxx_pending_names __asm__("DAT_004bcc88");
extern char str_member_function_for_local_class_m[] __asm__("s_member_function_for_local_class_m_004a4320");
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code) __asm__("FUN_004339c7");
int __cdecl cxx_declare_member_function(char specifier_code, char mark_special_member, SdsTypeHeaderCandidate *function_type, int declaration_kind, int access_bits, char read_inline_tokens) __asm__("FUN_0041c061");

int __cdecl cxx_declare_member_function(char specifier_code, char mark_special_member, SdsTypeHeaderCandidate *function_type, int declaration_kind, int access_bits, char read_inline_tokens)
{
  unsigned int return_type_referent;
  unsigned int return_type_payload;
  SdsTypeDescriptorCandidate *return_type_descriptor;
  SdsNominalRecordCandidate *new_formals;
  SdsNominalRecordCandidate *old_formals;
  int work_count;
  SdsNominalRecordCandidate *declaration_scope;
  SdsNameListBlock **inline_body_head;
  SdsClassLookupState saved_class_lookup;
  SdsNominalRecordCandidate *visited_bases[64];
  int next_code;
  SdsNominalRecordCandidate *record_cursor;
  SdsTypeHeaderCandidate rebuilt_function_type;
  SdsNominalRecordCandidate *record_view;
  char friend_name[256];
  int brace_depth;
  int override_flags;
  int declaration_bits;
  SdsTypeHeaderCandidate conversion_type_copy;
  char *stored_name;

  declaration_bits = 0;
  declaration_scope = cxx_current_class;
  if ( specifier_code == 115 )
  {
    if ( cxx_explicit_scope && name_lookup_cache.depth )
      declaration_scope = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
    else
      declaration_scope = nullptr;
  }
  if ( declaration_kind )
  {
    if ( declaration_scope && !lib_strcmp(&identifier_text, declaration_scope->name_prefix_30) )
    {
      record_cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(function_type);
      record_view = *next_parameter_record(&record_cursor, &record_cursor);
      if ( record_view->record_class_14 != 115 && (record_view->type_header_18.kind_qualifiers & 0xC0) != 0 )
        ccm_raw_template_message(str_constructor_destructor_cannot_be);
      if ( declaration_kind != 1 || specifier_code == 115 && cxx_lookup_pending )
      {
        function_type->kind_qualifiers = 1;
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
        if ( record_view->record_class_14 != 115 )
        {
          while ( 1 )
          {
            record_view = *next_parameter_record(&record_cursor, &record_cursor);
            if ( record_view->record_class_14 == 115 )
              break;
            if ( plain_tagged_type(&record_view->type_header_18.kind_qualifiers)
              && (SdsNominalRecordCandidate *)ccm_function_descriptor(&record_view->type_header_18) == cxx_current_class )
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
        cxx_current_class->flags_08 |= 0x400u;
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
          work_count = (unsigned __int8)cxx_operator_type.derivation_count;
          if ( cxx_operator_type.derivation_count || (cxx_operator_type.kind_qualifiers & 0xFu) >= 9 && (cxx_operator_type.kind_qualifiers & 0xFu) <= 0xC )
          {
            if ( (cxx_operator_type.kind_qualifiers & 0xFu) >= 9 && (cxx_operator_type.kind_qualifiers & 0xFu) <= 0xC )
              ++work_count;
            copy_type_derivations(function_type, (int)&rebuilt_function_type, work_count);
            copy_words8((_DWORD *)&conversion_type_copy, (const _DWORD *)&cxx_operator_type);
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
            if ( (cxx_operator_type.kind_qualifiers & 0xFu) >= 9 && (cxx_operator_type.kind_qualifiers & 0xFu) <= 0xC )
            {
              return_type_descriptor = struct_descriptor(&conversion_type_copy);
              set_derivation_at((int)&rebuilt_function_type, rebuilt_function_type.derivation_count, 0, (int)return_type_descriptor);
            }
            rebuilt_function_type.kind_qualifiers = cxx_operator_type.kind_qualifiers;
            copy_words8((_DWORD *)function_type, (const _DWORD *)&rebuilt_function_type);
          }
          else
          {
            function_type->kind_qualifiers = cxx_operator_type.kind_qualifiers;
          }
        }
      }
      else if ( specifier_code != 115 )
      {
        SdsTypeHeaderCandidate *type_path;
        record_cursor = cxx_find_in_lookup_scopes(&type_path, &work_count, &work_count, &saved_class_lookup, 0);
        if ( record_cursor )
        {
          if ( saved_class_lookup.depth != cxx_class_depth.depth && record_cursor->record_class_14 == 99 )
            report_format_0x12(str_function_hides_type_name, (int)&identifier_text);
        }
      }
    }
  }
  else
  {
    if ( cxx_scope_qualifier && !cxx_operator_symbol )
      ccm_raw_template_message(str_conversion_function_cannot_have_r);
    if ( specifier_code == 89 && !lib_strcmp(&identifier_text, cxx_current_class->name_prefix_30) )
      ccm_raw_template_message(str_constructor_destructor_cannot_be_004a422c);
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
  next_code = 0;
  if ( listing_open )
    listing_note_label(&identifier_text, 1);
  if ( specifier_code == 115 )
  {
    declaration_bits = 0x20000;
    if ( declaration_scope )
    {
      record_cursor = cxx_find_matching_member_function(declaration_scope, function_type);
      if ( !identifier_text || identifier_text == 126 )
        cxx_append_identifier_component(declaration_scope->name_prefix_30);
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
    if ( record_cursor && !types_assignable(function_type, &record_cursor->type_header_18.kind_qualifiers, 1) )
      cxx_report_overload_mismatch(function_type, &record_cursor->type_header_18);
    if ( !declaration_scope || !record_cursor )
      ccm_create_internal_symbol((_DWORD *)&record_cursor, &identifier_text, 98, 0);
    goto finish_member_record;
  }
  record_cursor = cxx_find_matching_member_function(cxx_current_class, function_type);
  if ( record_cursor )
  {
    if ( !types_assignable(function_type, &record_cursor->type_header_18.kind_qualifiers, 1)
      && header_is_function(function_type)
      && header_is_function(&record_cursor->type_header_18) )
    {
      old_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(&record_cursor->type_header_18);
      new_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(function_type);
      if ( !parameters_assignable(new_formals, old_formals, 9) )
      {
        ccm_raw_template_message(str_parameter_list_not_sufficiently_d);
        goto check_member_declaration;
      }
      if ( cxx_compare_function_types(function_type, &record_cursor->type_header_18, 8, 0) )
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
    cxx_append_identifier_component(declaration_scope->name_prefix_30);
  }
  ccm_create_internal_symbol((_DWORD *)&record_cursor, &identifier_text, 98, 0);
  if ( (declaration_bits & 0xC0000) != 0 )
  {
    stored_name = record_cursor->name_prefix_30;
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
  copy_words8((_DWORD *)&record_cursor->type_header_18, (const _DWORD *)function_type);
  if ( access_bits )
    record_view->flags_08 |= access_bits;
  if ( mark_special_member )
    record_view->flags_08 |= 0x4000u;
  if ( specifier_code == 89 )
  {
    record_view->flags_08 |= 0x2000000u;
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
        cxx_current_class->flags_08 |= 0x20u;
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
      if ( next_code == 11 )
      {
        next_token();
        if ( next_token() == 60 && (copy_number_token_text(), !lib_strcmp(str_pure_specifier_zero, &identifier_text)) )
        {
          if ( (declaration_bits & 0x10000) != 0 )
          {
            declaration_bits |= 0x400000u;
            cxx_current_class->flags_08 |= 0x8000u;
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
  *(_DWORD *)&record_cursor->flags_04 = declaration_bits;
  if ( read_inline_tokens )
  {
    if ( next_code != 11 && ((next_code = peek_token(), next_code == 39) || next_code == 43) )
    {
      if ( specifier_code == 115 && (record_cursor->flags_08 & 0x4000000) != 0 )
        report_error_with_text(str_friend_function_redefined, (int)&identifier_text);
      record_cursor->flags_08 |= 0x4004000u;
      inline_body_head = &cxx_pending_names_count[cxx_class_depth.depth];
      if ( token_replay_list )
      {
        record_cursor = (SdsNominalRecordCandidate *)token_replay_list->current;
      }
      else
      {
        if ( !token_recording_stream )
        {
          token_recording_stream = &cxx_inline_recording_stream;
          if ( !*inline_body_head )
            initialize_token_replay(token_recording_stream);
        }
        record_cursor = (SdsNominalRecordCandidate *)token_recording_stream->last;
      }
      if ( !home_frames_off )
        append_symbol_to_block_list(record_cursor, inline_body_head);
      brace_depth = 0;
      while ( 1 )
      {
        next_code = next_token();
        if ( next_code == 63 )
          break;
        if ( next_code == 40 && !--brace_depth )
          break;
        if ( next_code == 39 )
          ++brace_depth;
        if ( next_code == 57 )
        {
          copy_token_name();
          cxx_record_pending_name(&cxx_pending_names);
        }
      }
      if ( *inline_body_head )
        token_recording_stream = nullptr;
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
    record_cursor->flags_08 |= 0x4004000u;
    inline_body_head = &cxx_pending_names_count[cxx_class_depth.depth];
    if ( !token_recording_stream )
    {
      token_recording_stream = &cxx_inline_recording_stream;
      if ( !*inline_body_head )
        initialize_token_replay(token_recording_stream);
    }
    record_cursor = (SdsNominalRecordCandidate *)token_recording_stream->last;
    if ( !home_frames_off )
      append_symbol_to_block_list(record_cursor, inline_body_head);
    brace_depth = 0;
    record_scanned_token(token_recording_stream, 39);
    record_scanned_token(token_recording_stream, 40);
    if ( *inline_body_head )
      token_recording_stream = nullptr;
    return 1;
  }
}
