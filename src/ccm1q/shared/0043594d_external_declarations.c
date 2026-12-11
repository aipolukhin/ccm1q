/* 0043594d external_declarations (READ: file-scope declaration loop) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern char opt_50_dialect __asm__("DAT_004be690");
extern int peek_token(void) __asm__("FUN_0041a8b7");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl parse_asm_statement(char, int) __asm__("FUN_004058e0");
extern int home_frames_off __asm__("DAT_004be754");
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _BYTE *) __asm__("FUN_00488640");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_valid_only_inside_class[] __asm__("s_'%s'_valid_only_inside_class_004a5d00");
extern char str_virtual[] __asm__("s_virtual_004a5e60");
extern char str_friend[] __asm__("s_friend_004a5e68");
extern char current_storage_class __asm__("DAT_004bdc14");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_file_scope_identifiers_cannot_be[] __asm__("s_file_scope_identifiers_cannot_be_004a5be8");
extern char str_templates_must_be_declared_globa[] __asm__("s_templates_must_be_declared_globa_004a5e70");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl cxx_complete_class_members(SdsNominalRecordCandidate *) __asm__("FUN_0044ae40");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int __cdecl unget_token(void) __asm__("FUN_0041a869");
extern int __cdecl parse_declared_type(_DWORD *, int, int) __asm__("FUN_00437ce9");
extern int __cdecl report_syntax_error(char *Source) __asm__("FUN_00418df8");
extern char str_skipping_garbage_004a5e94[] __asm__("s_skipping_garbage_004a5e94");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl cxx_member_definition(int, int, int, SdsTypeHeaderCandidate *, _BYTE *) __asm__("FUN_0042a436");
extern char __cdecl cxx_operator_declaration(SdsNominalRecordCandidate *, int, SdsTypeHeaderCandidate *) __asm__("FUN_00463a95");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int name_lookup_cache[] __asm__("DAT_004bdbc0");
extern char str_cannot_instantiate_abstract_clas[] __asm__("s_cannot_instantiate_abstract_clas_004a52c8");
extern BOOL __cdecl cxx_is_abstract_class(SdsTypeHeaderCandidate *, int) __asm__("FUN_0042fda1");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern char str_register_storage_class_invalid[] __asm__("s_register_storage_class_invalid_004a5c10");
extern void __cdecl cxx_merge_function_defaults(SdsNominalRecordCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042b786");
extern char str_missing_explicit_argument_list[] __asm__("s_missing_explicit_argument_list_004a5ea8");
extern char str_cannot_declare_functions_in_data[] __asm__("s_cannot_declare_functions_in_data_004a5c80");
extern char str_cannot_declare_one_function_insi[] __asm__("s_cannot_declare_one_function_insi_004a5cb0");
extern _DWORD __cdecl find_symbol_of_type(unsigned int flags, SdsTypeHeaderCandidate *) __asm__("FUN_004307e1");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");
extern int cxx_class_depth __asm__("DAT_004bcc30");
extern char str_extern_function_cannot_be_inl[] __asm__("s_'extern'_function_cannot_be_'inl_004a5ec8");
extern int cxx_function_record __asm__("DAT_004bdc18");
extern void __cdecl cxx_scan_function_for_inline(SdsTypeHeaderCandidate *, int, int) __asm__("FUN_0044b976");
extern char __cdecl dofunc(SdsTypeHeaderCandidate *, int, int (__cdecl *)(int)) __asm__("FUN_00445424");
extern int __cdecl compound_statement(int) __asm__("FUN_00411770");
extern _DWORD __cdecl mark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0043581d");
extern char str_inline_applies_only_to_functio[] __asm__("s_'inline'_applies_only_to_functio_004a5b68");
extern char str_operator_applies_only_to_funct[] __asm__("s_'operator'_applies_only_to_funct_004a5b90");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int initializer_follows(void) __asm__("FUN_00437059");
extern _DWORD __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int, _DWORD) __asm__("FUN_00434dc5");
extern char str_function_declared_both_extern_an[] __asm__("s_function_declared_both_extern_an_004a5ef0");
extern char str_local_static_function_declaratio[] __asm__("s_local_static_function_declaratio_004a5f1c");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern char str_initializer_invalid_for_extern[] __asm__("s_initializer_invalid_for_extern_004a5f40");
extern int __cdecl global_register_number(const char *name) __asm__("FUN_00417f3f");
extern char str_global_register_not_defined_on_c[] __asm__("s_global_register_not_defined_on_c_004a5c30");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char str_type_mismatch_on[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern _DWORD __cdecl types_assignable(int, SdsTypeHeaderCandidate *, int) __asm__("FUN_004871ea");
extern char str_inconsistent_linkage_for[] __asm__("s_inconsistent_linkage_for_'%s'_004a5b48");
extern BOOL __cdecl cxx_linkage_differs(SdsNominalRecordCandidate *) __asm__("FUN_0042a033");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl cxx_class_has_constructor(const SdsTypeHeaderCandidate *) __asm__("FUN_00426c96");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl type_alignment(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486713");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern void __cdecl redirect_static_initializer_actions(int) __asm__("FUN_0040b0ba");
extern _DWORD __cdecl parse_declaration_initializer(int, int, int) __asm__("FUN_004370d9");
extern int __cdecl cxx_queue_declared_object_destructor(SdsNominalRecordCandidate *, int) __asm__("FUN_0043b7fe");
extern char str_missing_initializer_for_const[] __asm__("s_missing_initializer_for_const_'%_004a5d20");
extern _DWORD __cdecl add_data_pad(int, int) __asm__("FUN_0040a059");
extern int __cdecl cxx_initialize_declared_object(SdsNominalRecordCandidate *, int) __asm__("FUN_0042690d");
extern char str_reference_must_be_initialized[] __asm__("s_reference_must_be_initialized_004a5d48");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int registers_taken __asm__("DAT_004bdc24");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern char str_global_register_of_invalid_type[] __asm__("s_global_register_of_invalid_type_004a5c60");
extern int __cdecl allocate_rule_register(char, int, char *Source) __asm__("FUN_004340d0");
extern int __cdecl class_register_free(_BYTE *) __asm__("FUN_004341cc");
extern int current_block_scope __asm__("DAT_004be878");
extern _DWORD __cdecl add_local_decl(int) __asm__("FUN_00409acf");
extern int __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char unreachable_statement_warning[] __asm__("DAT_004a2118");
extern _DWORD warning_enabled(_DWORD, const char *, ...) __asm__("FUN_0045584f");
extern char opt_19 __asm__("DAT_004be659");
extern int stack_alignment __asm__("DAT_004bc810");
extern int frame_temporary_bytes __asm__("DAT_004bd694");
extern char str_invalid_type_declaration[] __asm__("s_invalid_type_declaration_004a5f60");
extern char str_name_missing_for_declaration[] __asm__("s_name_missing_for_declaration_004a5d68");
extern char str_static_extern_must_apply_to_obje[] __asm__("s_static/extern_must_apply_to_obje_004a5f7c");
struct SdsNameListBlock;
extern void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeaderCandidate *, struct SdsNameListBlock *const *, const short *) __asm__("FUN_0048bc20");
extern _DWORD __cdecl typedef_tag_type(int, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042a96e");
int __cdecl external_declarations(int scope_kind, char default_storage, int inside_linkage_block, int initializer_flags) __asm__("FUN_0043594d");

int __cdecl external_declarations(int scope_kind, char default_storage, int inside_linkage_block, int initializer_flags)
{
  unsigned int class_descriptor; // eax
  char register_type_class; // al
  char *static_label_text; // eax
  char *local_static_label_text; // eax
  int initializer_result; // eax
  int register_number_argument; // [esp-8h] [ebp-E8h]
  SdsTypeHeaderCandidate specifier_type; // [esp+1Ch] [ebp-C4h] BYREF
  _DWORD previous_type[2]; // [esp+24h] [ebp-BCh] BYREF
  int declarators_seen; // [esp+2Ch] [ebp-B4h]
  int declarator_has_arguments; // [esp+30h] [ebp-B0h]
  char storage_class_seen[4]; // [esp+34h] [ebp-ACh] BYREF
  _BYTE inline_seen[4]; // [esp+38h] [ebp-A8h] BYREF
  int object_size; // [esp+3Ch] [ebp-A4h]
  char effective_storage; // [esp+40h] [ebp-A0h]
  char linkage_class; // [esp+44h] [ebp-9Ch] BYREF
  int declarations_count; // [esp+48h] [ebp-98h]
  int data_space_kind; // [esp+4Ch] [ebp-94h]
  int data_space_bytes; // [esp+50h] [ebp-90h]
  char storage_class; // [esp+54h] [ebp-8Ch]
  BOOL cxx_class_with_constructor; // [esp+58h] [ebp-88h]
  _DWORD saved_class_lookup[17]; // [esp+5Ch] [ebp-84h] BYREF
  int next_token_value; // [esp+A0h] [ebp-40h]
  int has_initializers; // [esp+A4h] [ebp-3Ch]
  int existing_symbol; // [esp+A8h] [ebp-38h]
  char *linkage_out; // [esp+ACh] [ebp-34h]
  SdsTypeHeaderCandidate type_header; // [esp+B0h] [ebp-30h] BYREF
  signed __int8 kind_qualifiers; // [esp+B8h] [ebp-28h]
  int defines_type; // [esp+BCh] [ebp-24h]
  int symbol_view; // [esp+C0h] [ebp-20h]
  int cxx_member_function_record; // [esp+C4h] [ebp-1Ch]
  unsigned int label_id; // [esp+C8h] [ebp-18h]
  int has_initializer; // [esp+CCh] [ebp-14h]
  int declared_symbol; // [esp+D0h] [ebp-10h] BYREF
  int register_number; // [esp+D4h] [ebp-Ch]
  BOOL no_specifiers; // [esp+D8h] [ebp-8h]
  int scratch_value; // [esp+DCh] [ebp-4h]

  has_initializers = 0;
  declarations_count = 0;
  if ( opt_50_dialect && scope_kind == 1 )
    linkage_out = &linkage_class;
  else
    linkage_out = nullptr;
  linkage_class = 1;
  while ( 1 )
  {
    next_token_value = peek_token();
    if ( next_token_value == 63 )
      return has_initializers;
    if ( inside_linkage_block && next_token_value == 40 )
      return has_initializers;
    if ( scope_kind == 1 && next_token_value == 98 )
    {
      next_token();
      parse_asm_statement(0, home_frames_off);
      expect_token(32);
      continue;
    }
    defines_type = parse_type_specifiers(&specifier_type, storage_class_seen, inline_seen, linkage_out);
    kind_qualifiers = specifier_type.kind_qualifiers;
    no_specifiers = !specifier_type.kind_qualifiers && !storage_class_seen[0];
    if ( no_specifiers && scope_kind != 1 )
      return has_initializers;
    if ( storage_class_seen[0] == 126 || storage_class_seen[0] == 115 )
    {
      report_error_with_text(str_valid_only_inside_class, (int)&str_virtual[(str_friend - str_virtual) & ((storage_class_seen[0] == 126) - 1)]);
      storage_class_seen[0] = 0;
    }
    if ( scope_kind == 1 )
    {
      if ( storage_class_seen[0] == 77 && linkage_class != 1 && peek_token() == 39 )
      {
        next_token();
        has_initializers = external_declarations(1, linkage_class, 1, initializer_flags);
        current_storage_class = default_storage;
        expect_token(40);
        continue;
      }
      if ( storage_class_seen[0] == 66 )
      {
        ccm_raw_template_message(str_file_scope_identifiers_cannot_be);
        storage_class_seen[0] = 0;
      }
      if ( !specifier_type.kind_qualifiers )
        specifier_type.kind_qualifiers = 20;
    }
    else
    {
      if ( storage_class_seen[0] == 122 )
        ccm_raw_template_message(str_templates_must_be_declared_globa);
      if ( !specifier_type.kind_qualifiers )
        specifier_type.kind_qualifiers = 20;
    }
    declarators_seen = 0;
    if ( linkage_class == 1 )
      current_storage_class = default_storage;
    else
      current_storage_class = linkage_class;
    if ( opt_50_dialect )
    {
      if ( defines_type )
      {
        if ( !home_frames_off )
        {
          scratch_value = specifier_type.kind_qualifiers & 0xF;
          if ( scratch_value == 10 || scratch_value == 12 )
          {
            class_descriptor = ccm_function_descriptor(&specifier_type);
            cxx_complete_class_members((SdsNominalRecordCandidate *)class_descriptor);
          }
        }
      }
    }
    if ( identifier_pending )
    {
      next_token_value = 57;
      goto LABEL_49;
    }
LABEL_47:
    next_token_value = next_token();
    if ( next_token_value == 32 )
      goto LABEL_296;
    unget_token();
LABEL_49:
    storage_class = storage_class_seen[0];
    declarator_has_arguments = parse_declared_type(&specifier_type, (int)&type_header, 5);
    if ( no_specifiers && !identifier_text && scope_kind == 1 )
    {
      report_syntax_error(str_skipping_garbage_004a5e94);
      continue;
    }
    cxx_member_function_record = 0;
    if ( opt_50_dialect )
    {
      if ( cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
      {
        cxx_member_function_record = cxx_member_definition(scope_kind, storage_class_seen[0], kind_qualifiers, &type_header, inline_seen);
        storage_class_seen[0] = 0;
      }
      else
      {
        if ( inline_seen[0] && !storage_class_seen[0] )
        {
          storage_class = 89;
          storage_class_seen[0] = 89;
        }
        if ( cxx_scope_qualifier )
          cxx_operator_declaration(0, storage_class_seen[0], &type_header);
      }
    }
    if ( header_is_function(&type_header) )
    {
      if ( opt_50_dialect && cxx_is_abstract_class(&type_header, 1) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( storage_class != 92 )
      {
        if ( opt_50_dialect && defines_type )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( storage_class == 84 && scope_kind == 1 )
        {
          ccm_raw_template_message(str_register_storage_class_invalid);
          storage_class = 0;
        }
        if ( opt_50_dialect )
        {
          if ( cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
            cxx_merge_function_defaults((SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])], &type_header);
          else
            cxx_merge_function_defaults(0, &type_header);
        }
        next_token_value = peek_token();
        if ( next_token_value != 44 && next_token_value != 32 )
        {
          if ( !declarator_has_arguments )
            ccm_raw_template_message(str_missing_explicit_argument_list);
          if ( declarators_seen )
            ccm_raw_template_message(str_cannot_declare_functions_in_data);
          if ( scope_kind != 1 )
          {
            ccm_raw_template_message(str_cannot_declare_one_function_insi);
            storage_class = 0;
          }
          declared_symbol = 0;
          if ( (!storage_class || storage_class == 77) && (!opt_50_dialect || !cxx_explicit_scope || !LOWORD(name_lookup_cache[0])) )
          {
            declared_symbol = find_symbol_of_type(4u, &type_header);
            if ( declared_symbol )
            {
              if ( (*(_BYTE *)(declared_symbol + 8) & 1) != 0 )
                storage_class = 89;
            }
          }
          if ( opt_50_dialect && cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
          {
            cxx_current_class = (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])];
            cxx_copy_lookup_state((void *)(&cxx_class_depth), (const void *)(name_lookup_cache));
          }
          if ( inline_seen[0] && storage_class == 77 )
          {
            ccm_raw_template_message(str_extern_function_cannot_be_inl);
            inline_seen[0] = 0;
          }
          existing_symbol = cxx_function_record;
          cxx_function_record = cxx_member_function_record;
          if ( inline_seen[0]
            || cxx_function_record && (*(_BYTE *)(cxx_function_record + 9) & 0x40) != 0
            || declared_symbol && (*(_BYTE *)(declared_symbol + 9) & 0x40) != 0 )
          {
            cxx_scan_function_for_inline(&type_header, storage_class, 1);
          }
          else
          {
            dofunc(&type_header, storage_class, compound_statement);
          }
          cxx_function_record = existing_symbol;
          if ( opt_50_dialect && (_WORD)cxx_class_depth )
          {
            LOWORD(cxx_class_depth) = 0;
            cxx_current_class = nullptr;
          }
          ++declarators_seen;
          ++declarations_count;
          goto LABEL_296;
        }
        storage_class = 77;
      }
      mark_parameters(&type_header);
    }
    else if ( opt_50_dialect )
    {
      if ( cxx_is_abstract_class(&type_header, 0) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( inline_seen[0] )
      {
        ccm_raw_template_message(str_inline_applies_only_to_functio);
        inline_seen[0] = 0;
      }
      if ( cxx_scope_qualifier )
        ccm_raw_template_message(str_operator_applies_only_to_funct);
    }
    ++declarators_seen;
    ++declarations_count;
    if ( storage_class || scope_kind == 1 )
      effective_storage = storage_class;
    else
      effective_storage = 66;
    switch ( effective_storage )
    {
      case 'B':
        goto LABEL_137;
      case 'M':
        if ( scope_kind == 1 && storage_class_seen[0] == 77 && !header_is_function(&type_header) && initializer_follows() )
        {
          storage_class = 0;
          goto LABEL_204;
        }
        if ( storage_class_seen[0] == 89 )
          existing_symbol = find_symbol_of_type(4u, &type_header);
        declared_symbol = declare_implicit_symbol(&type_header, 1, 0);
        if ( storage_class_seen[0] == 89 )
        {
          if ( opt_50_dialect && existing_symbol && (*(_BYTE *)(existing_symbol + 8) & 1) == 0 )
            ccm_raw_template_message(str_function_declared_both_extern_an);
          *(_DWORD *)(declared_symbol + 8) |= 1u;
          if ( opt_50_dialect && scope_kind != 1 )
            ccm_raw_template_message(str_local_static_function_declaratio);
        }
        if ( inline_seen[0] )
          *(_DWORD *)(declared_symbol + 8) |= 0x4000u;
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( initializer_follows() )
          ccm_raw_template_message(str_initializer_invalid_for_extern);
        goto LABEL_291;
      case 'T':
        if ( scope_kind == 1 )
        {
          register_number = global_register_number(&identifier_text);
          if ( register_number < 0 )
          {
            ccm_raw_template_message(str_global_register_not_defined_on_c);
            storage_class = 0;
LABEL_204:
            scratch_value = current_storage_class;
            label_id = 0;
            declared_symbol = ccm_find_internal_symbol(4);
            if ( declared_symbol )
            {
              symbol_view = declared_symbol;
              if ( *(_BYTE *)(declared_symbol + 20) == 1 || *(_BYTE *)(symbol_view + 20) == 100 )
              {
                if ( opt_50_dialect && *(_BYTE *)(symbol_view + 21) != 1 )
                  scratch_value = *(char *)(symbol_view + 21);
                label_id = *(_DWORD *)(symbol_view + 12);
                copy_words8(previous_type, (_DWORD *)(symbol_view + 24));
                if ( !types_assignable(&type_header, previous_type, opt_50_dialect != 0) )
                  report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
                if ( opt_50_dialect )
                {
                  if ( storage_class == 89 && (symbol_view = declared_symbol, (*(_BYTE *)(declared_symbol + 8) & 1) == 0) || cxx_linkage_differs((SdsNominalRecordCandidate *)declared_symbol) )
                    report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
                }
              }
              else
              {
                report_error_with_text(str_identifier_redefined, (int)&identifier_text);
              }
            }
            if ( !storage_class && effective_storage == 89 && !declared_symbol )
              storage_class = 89;
            if ( !declared_symbol || *(_BYTE *)(declared_symbol + 20) != 1 )
              ccm_create_internal_symbol(&declared_symbol, &identifier_text, 8, 1);
            symbol_view = declared_symbol;
            copy_words8((_DWORD *)(declared_symbol + 24), &type_header);
            if ( opt_50_dialect && current_storage_class != scratch_value )
              *(_BYTE *)(symbol_view + 21) = scratch_value;
            *(_BYTE *)(symbol_view + 20) = 8;
            *(_DWORD *)(symbol_view + 8) &= ~0x20u;
            if ( storage_class == 89 )
              *(_DWORD *)(symbol_view + 8) |= 1u;
            if ( listing_open )
              listing_note_label(&identifier_text, 1);
            cxx_class_with_constructor = opt_50_dialect && type_base_code(&type_header) == 10 && cxx_class_has_constructor(&type_header);
            has_initializer = initializer_follows();
            if ( !has_initializer || cxx_class_with_constructor )
              object_size = backend_type_size_bytes(&type_header);
            scratch_value = type_alignment(&type_header);
            if ( !ccm_qualifier_test(&type_header, 0x40u, 1u) || cxx_class_with_constructor )
            {
              if ( !has_initializer || cxx_class_with_constructor )
              {
                data_space_kind = 3;
                data_space_bytes = object_size;
              }
              else
              {
                data_space_kind = 2;
                data_space_bytes = 0;
              }
            }
            else
            {
              data_space_kind = 4;
              data_space_bytes = 0;
            }
            if ( scope_kind == 1 )
            {
              if ( opt_50_dialect && cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
              {
                if ( !label_id )
                  label_id = ccm_new_internal_name_id();
                *(_DWORD *)(declared_symbol + 12) = label_id;
                static_label_text = gensym(label_id);
                add_data_space(data_space_kind, 0, scratch_value, data_space_bytes, static_label_text);
              }
              else
              {
                add_data_space(data_space_kind, storage_class != 89, scratch_value, data_space_bytes, &identifier_text);
              }
            }
            else
            {
              *(_DWORD *)(declared_symbol + 12) = ccm_new_internal_name_id();
              local_static_label_text = gensym(*(_DWORD *)(declared_symbol + 12));
              add_data_space(data_space_kind, 0, scratch_value, data_space_bytes, local_static_label_text);
            }
            if ( has_initializer )
            {
              LOWORD(saved_class_lookup[0]) = -1;
              if ( opt_50_dialect && cxx_explicit_scope && LOWORD(name_lookup_cache[0]) )
              {
                cxx_current_class = (SdsNominalRecordCandidate *)name_lookup_cache[SLOWORD(name_lookup_cache[0])];
                cxx_copy_lookup_state((void *)(saved_class_lookup), (const void *)(&cxx_class_depth));
                cxx_copy_lookup_state((void *)(&cxx_class_depth), (const void *)(name_lookup_cache));
              }
              initializer_space_kind = data_space_kind;
              if ( cxx_class_with_constructor && ccm_qualifier_test(&type_header, 0x40u, 1u) && scope_kind == 1 )
                redirect_static_initializer_actions(0);
              initializer_result = parse_declaration_initializer(declared_symbol, scope_kind, initializer_flags);
              has_initializers |= initializer_result;
              if ( opt_50_dialect )
              {
                if ( SLOWORD(saved_class_lookup[0]) <= 0 )
                {
                  if ( !LOWORD(saved_class_lookup[0]) && (_WORD)cxx_class_depth )
                  {
                    LOWORD(cxx_class_depth) = 0;
                    cxx_current_class = nullptr;
                  }
                }
                else
                {
                  cxx_copy_lookup_state((void *)(&cxx_class_depth), (const void *)(saved_class_lookup));
                  cxx_current_class = (SdsNominalRecordCandidate *)saved_class_lookup[SLOWORD(saved_class_lookup[0])];
                }
                cxx_queue_declared_object_destructor((SdsNominalRecordCandidate *)declared_symbol, scope_kind);
              }
            }
            else
            {
              if ( ccm_qualifier_test(&type_header, 0x40u, 1u) )
              {
                if ( opt_50_dialect && !cxx_class_has_constructor(&type_header) )
                  report_error_with_text(str_missing_initializer_for_const, (int)&identifier_text);
                initializer_space_kind = data_space_kind;
                if ( opt_50_dialect && scope_kind == 1 )
                  redirect_static_initializer_actions(data_space_kind == 4 ? 0x11 : 0);
                data_space_kind = initializer_space_kind;
                if ( initializer_space_kind != 3 )
                  add_data_pad(data_space_kind, object_size);
              }
              if ( opt_50_dialect )
              {
                if ( cxx_initialize_declared_object((SdsNominalRecordCandidate *)declared_symbol, scope_kind) && scope_kind != 1 )
                  has_initializers = 1;
                if ( derivation_has_kind8(&type_header) )
                  ccm_raw_template_message(str_reference_must_be_initialized);
              }
            }
            goto LABEL_291;
          }
          registers_taken = 0;
          register_number_argument = register_number;
          register_type_class = backend_type_class(&type_header);
          if ( allocate_rule_register(register_type_class, register_number_argument, &identifier_text) < 0 )
          {
            ccm_raw_template_message(str_global_register_of_invalid_type);
            storage_class = 0;
            goto LABEL_204;
          }
          existing_symbol = ccm_find_internal_symbol(4);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol(&declared_symbol, &identifier_text, 97, 1);
          symbol_view = declared_symbol;
          copy_words8((_DWORD *)(declared_symbol + 24), &type_header);
          *(_DWORD *)(symbol_view + 4) = register_number;
        }
        else
        {
          if ( class_register_free(&type_header) == -1 )
            storage_class = 0;
LABEL_137:
          existing_symbol = ccm_find_internal_symbol(4);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol(&declared_symbol, &identifier_text, 96, 1);
          symbol_view = declared_symbol;
          copy_words8((_DWORD *)(declared_symbol + 24), &type_header);
          *(_DWORD *)(symbol_view + 4) = 0;
          *(_DWORD *)(symbol_view + 8) |= 0x100u;
          *(_DWORD *)(symbol_view + 44) = current_block_scope;
          if ( storage_class )
          {
            if ( storage_class == 84 )
              *(_DWORD *)(symbol_view + 8) |= 0x800u;
            else
              *(_DWORD *)(symbol_view + 8) |= 0x1000u;
          }
          if ( !home_frames_off )
            add_local_decl(declared_symbol);
          if ( !initializer_follows() || scope_kind == 1 )
          {
            if ( opt_50_dialect )
            {
              if ( cxx_initialize_declared_object((SdsNominalRecordCandidate *)declared_symbol, scope_kind) )
                has_initializers = 1;
              if ( ccm_qualifier_test(&type_header, 0x40u, 1u) && !cxx_class_has_constructor(&type_header) )
                report_error_with_text(str_missing_initializer_for_const, (int)&identifier_text);
              if ( derivation_has_kind8(&type_header) )
                ccm_raw_template_message(str_reference_must_be_initialized);
            }
          }
          else
          {
            has_initializers = 1;
            if ( warning_enabled(opt_19, unreachable_statement_warning) && scope_kind == 2 )
            {
              ccm_pragma_warning(unreachable_statement_warning);
              scope_kind = 4;
            }
            parse_declaration_initializer(declared_symbol, scope_kind, initializer_flags);
            if ( opt_50_dialect )
              cxx_queue_declared_object_destructor((SdsNominalRecordCandidate *)declared_symbol, scope_kind);
          }
          object_size = backend_type_size_bytes((SdsTypeHeaderCandidate *)(declared_symbol + 24));
          if ( scope_kind != 1 )
          {
            while ( ((stack_alignment - 1) & object_size) != 0 )
              ++object_size;
            frame_temporary_bytes += object_size;
          }
        }
LABEL_291:
        next_token_value = next_token();
        if ( next_token_value == 44 )
          goto LABEL_47;
        if ( next_token_value != 32 )
        {
          unget_token();
          ccm_raw_template_message(str_invalid_type_declaration);
        }
LABEL_296:
        if ( opt_50_dialect && !declarators_seen && next_token_value == 32 )
        {
          scratch_value = specifier_type.kind_qualifiers & 0xF;
          if ( storage_class_seen[0] == 92 || specifier_type.derivation_count )
          {
LABEL_309:
            ccm_raw_template_message(str_name_missing_for_declaration);
          }
          else if ( scratch_value != 12 || (declared_symbol = ccm_function_descriptor(&specifier_type), *(_BYTE *)(declared_symbol + 48)) )
          {
            if ( kind_qualifiers && scratch_value != 10 && scratch_value != 12 && scratch_value != 9 )
              goto LABEL_309;
            if ( storage_class_seen[0] == 89 || storage_class_seen[0] == 77 )
              ccm_raw_template_message(str_static_extern_must_apply_to_obje);
          }
          else
          {
            cxx_promote_anonymous_union_members(scope_kind, storage_class_seen[0], &specifier_type, 0, 0);
          }
        }
        if ( opt_50_dialect && scope_kind != 1 && next_token_value == 32 )
          return has_initializers;
        break;
      case '\\':
        existing_symbol = ccm_find_internal_symbol(4);
        if ( existing_symbol && (!opt_50_dialect || !types_assignable(existing_symbol + 24, &type_header, 1)) )
          report_error_with_text(str_identifier_redefined, (int)&identifier_text);
        if ( listing_open )
          listing_note_label(&identifier_text, 1);
        symbol_view = *ccm_create_internal_symbol(&declared_symbol, &identifier_text, 99, 1);
        copy_words8((_DWORD *)(symbol_view + 24), &type_header);
        if ( typedef_tag_type(declared_symbol, &type_header) )
          copy_words8(&specifier_type, &type_header);
        goto LABEL_291;
      default:
        if ( opt_50_dialect && !storage_class && ccm_qualifier_test(&type_header, 0x40u, 1u) && !cxx_explicit_scope )
          effective_storage = 89;
        goto LABEL_204;
    }
  }
}
