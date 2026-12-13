#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "ir_data_actions.h"
#include "symbol_kinds.h"
extern int peek_token(void);
extern int next_token();
extern int __cdecl parse_asm_statement(char, int);
extern int home_frames_off;
extern unsigned int __cdecl expect_token(int);
extern int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_valid_only_inside_class[];
extern char str_virtual[];
extern char str_friend[];
extern char current_storage_class;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_file_scope_identifiers_cannot_be[];
extern char str_templates_must_be_declared_globa[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_complete_class_members(SdsSymbol *);
extern int identifier_pending;
extern int __cdecl unget_token(void);
extern int __cdecl parse_declared_type(unsigned int *, int, int);
extern int __cdecl report_syntax_error(char *Source);
extern char str_skipping_garbage[];
extern char identifier_text;
extern SdsSymbol *__cdecl cxx_member_definition(int, int, int, SdsTypeHeader *, unsigned char *);
extern char __cdecl cxx_operator_declaration(SdsSymbol *, int, SdsTypeHeader *);
extern int cxx_scope_qualifier;
extern int cxx_explicit_scope;
extern int name_lookup_cache[];
extern char str_cannot_instantiate_abstract_clas[];
extern int __cdecl cxx_is_abstract_class(SdsTypeHeader *, int);
extern char str_type_definition_not_allowed_in_t[];
extern char str_register_storage_class_invalid[];
extern void __cdecl cxx_merge_function_defaults(SdsSymbol *, SdsTypeHeader *);
extern char str_missing_explicit_argument_list[];
extern char str_cannot_declare_functions_in_data[];
extern char str_cannot_declare_one_function_insi[];
extern unsigned int __cdecl find_symbol_of_type(unsigned int flags, SdsTypeHeader *);
extern SdsSymbol *cxx_current_class;
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern int cxx_class_depth;
extern char str_extern_function_cannot_be_inl[];
extern int cxx_function_record;
extern void __cdecl cxx_scan_function_for_inline(SdsTypeHeader *, int, int);
extern char __cdecl dofunc(SdsTypeHeader *, int, int (__cdecl *)(int));
extern int __cdecl compound_statement(int);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern char str_inline_applies_only_to_functio[];
extern char str_operator_applies_only_to_funct[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int initializer_follows(void);
extern unsigned int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int, unsigned int);
extern char str_function_declared_both_extern_an[];
extern char str_local_static_function_declaratio[];
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern char str_initializer_invalid_for_extern[];
extern int __cdecl global_register_number(const char *name);
extern char str_global_register_not_defined_on_c[];
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char str_type_mismatch_on[];
extern unsigned int __cdecl types_assignable(int, SdsTypeHeader *, int);
extern char str_inconsistent_linkage_for[];
extern int __cdecl cxx_linkage_differs(SdsSymbol *);
extern char str_identifier_redefined[];
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int __cdecl type_base_code(unsigned char *);
extern int __cdecl cxx_class_has_constructor(const SdsTypeHeader *);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern int ccm_new_internal_name_id();
extern unsigned char *__cdecl gensym(unsigned int);
extern int initializer_space_kind;
extern void __cdecl redirect_static_initializer_actions(int);
extern unsigned int __cdecl parse_declaration_initializer(int, int, int);
extern int __cdecl cxx_queue_declared_object_destructor(SdsSymbol *, int);
extern char str_missing_initializer_for_const[];
extern unsigned int __cdecl add_data_pad(int, int);
extern int __cdecl cxx_initialize_declared_object(SdsSymbol *, int);
extern char str_reference_must_be_initialized[];
extern int __cdecl derivation_has_kind8(SdsTypeHeader *type_header);
extern int registers_taken;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern char str_global_register_of_invalid_type[];
extern int __cdecl allocate_rule_register(char, int, char *Source);
extern int __cdecl class_register_free(unsigned char *);
extern int current_block_scope;
extern unsigned int __cdecl add_local_decl(int);
extern int __cdecl ccm_pragma_warning(char *Source);
extern char unreachable_statement_warning[];
extern unsigned int warning_enabled(unsigned int, const char *, ...);
extern int stack_alignment;
extern int frame_temporary_bytes;
extern char str_invalid_type_declaration[];
extern char str_name_missing_for_declaration[];
extern char str_static_extern_must_apply_to_obje[];
struct SdsNameListBlock;
extern void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeader *, struct SdsNameListBlock *const *, const short *);
extern unsigned int __cdecl typedef_tag_type(int, SdsTypeHeader *type_header);
int __cdecl external_declarations(int scope_kind, char default_storage, int inside_linkage_block, int initializer_flags);

int __cdecl external_declarations(int scope_kind, char default_storage, int inside_linkage_block, int initializer_flags)
{
  unsigned int class_descriptor;
  char register_type_class;
  char *static_label_text;
  char *local_static_label_text;
  int initializer_result;
  int register_number_argument;
  SdsTypeHeader specifier_type;
  unsigned int previous_type[2];
  int declarators_seen;
  int declarator_has_arguments;
  char storage_class_seen[4];
  unsigned char inline_seen[4];
  int object_size;
  char effective_storage;
  char linkage_class;
  int declarations_count;
  int data_space_kind;
  int data_space_bytes;
  char storage_class;
  int cxx_class_with_constructor;
  unsigned int saved_class_lookup[17];
  int next_token_value;
  int has_initializers;
  int existing_symbol;
  char *linkage_out;
  SdsTypeHeader type_header;
  signed char kind_qualifiers;
  int defines_type;
  int symbol_view;
  int cxx_member_function_record;
  unsigned int label_id;
  int has_initializer;
  int declared_symbol;
  int register_number;
  int no_specifiers;
  int scratch_value;

  has_initializers = 0;
  declarations_count = 0;
  if ( compiler_options.dialect && scope_kind == 1 )
    linkage_out = &linkage_class;
  else
    linkage_out = 0;
  linkage_class = 1;
  while ( 1 )
  {
    next_token_value = peek_token();
    if ( next_token_value == TOKEN_END_OF_FILE )
      return has_initializers;
    if ( inside_linkage_block && next_token_value == TOKEN_RIGHT_BRACE )
      return has_initializers;
    if ( scope_kind == 1 && next_token_value == TOKEN_KEYWORD_ASM )
    {
      next_token();
      parse_asm_statement(0, home_frames_off);
      expect_token(TOKEN_SEMICOLON);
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
      if ( storage_class_seen[0] == 77 && linkage_class != 1 && peek_token() == TOKEN_LEFT_BRACE )
      {
        next_token();
        has_initializers = external_declarations(1, linkage_class, 1, initializer_flags);
        current_storage_class = default_storage;
        expect_token(TOKEN_RIGHT_BRACE);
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
    if ( compiler_options.dialect )
    {
      if ( defines_type )
      {
        if ( !home_frames_off )
        {
          scratch_value = specifier_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
          if ( scratch_value == 10 || scratch_value == 12 )
          {
            class_descriptor = ccm_function_descriptor(&specifier_type);
            cxx_complete_class_members((SdsSymbol *)class_descriptor);
          }
        }
      }
    }
    if ( identifier_pending )
    {
      next_token_value = TOKEN_IDENTIFIER;
      goto parse_declarator_from_specifiers;
    }
read_next_declarator:
    next_token_value = next_token();
    if ( next_token_value == TOKEN_SEMICOLON )
      goto finish_declaration;
    unget_token();
parse_declarator_from_specifiers:
    storage_class = storage_class_seen[0];
    declarator_has_arguments = parse_declared_type(&specifier_type, (int)&type_header, 5);
    if ( no_specifiers && !identifier_text && scope_kind == 1 )
    {
      report_syntax_error(str_skipping_garbage);
      continue;
    }
    cxx_member_function_record = 0;
    if ( compiler_options.dialect )
    {
      if ( cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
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
      if ( compiler_options.dialect && cxx_is_abstract_class(&type_header, 1) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( storage_class != 92 )
      {
        if ( compiler_options.dialect && defines_type )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( storage_class == 84 && scope_kind == 1 )
        {
          ccm_raw_template_message(str_register_storage_class_invalid);
          storage_class = 0;
        }
        if ( compiler_options.dialect )
        {
          if ( cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
            cxx_merge_function_defaults((SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])], &type_header);
          else
            cxx_merge_function_defaults(0, &type_header);
        }
        next_token_value = peek_token();
        if ( next_token_value != TOKEN_COMMA && next_token_value != TOKEN_SEMICOLON )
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
          if ( (!storage_class || storage_class == 77) && (!compiler_options.dialect || !cxx_explicit_scope || !CCM1Q_LOW_U16(name_lookup_cache[0])) )
          {
            declared_symbol = find_symbol_of_type(4u, &type_header);
            if ( declared_symbol )
            {
              if ( (*(unsigned char *)(declared_symbol + 8) & 1) != 0 )
                storage_class = 89;
            }
          }
          if ( compiler_options.dialect && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
          {
            cxx_current_class = (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])];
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
            || cxx_function_record && (*(unsigned char *)(cxx_function_record + 9) & 0x40) != 0
            || declared_symbol && (*(unsigned char *)(declared_symbol + 9) & 0x40) != 0 )
          {
            cxx_scan_function_for_inline(&type_header, storage_class, 1);
          }
          else
          {
            dofunc(&type_header, storage_class, compound_statement);
          }
          cxx_function_record = existing_symbol;
          if ( compiler_options.dialect && (unsigned short)cxx_class_depth )
          {
            CCM1Q_LOW_U16(cxx_class_depth) = 0;
            cxx_current_class = 0;
          }
          ++declarators_seen;
          ++declarations_count;
          goto finish_declaration;
        }
        storage_class = 77;
      }
      mark_parameters(&type_header);
    }
    else if ( compiler_options.dialect )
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
        goto check_redefined_symbol;
      case 'M':
        if ( scope_kind == 1 && storage_class_seen[0] == 77 && !header_is_function(&type_header) && initializer_follows() )
        {
          storage_class = 0;
          goto determine_declaration_storage;
        }
        if ( storage_class_seen[0] == 89 )
          existing_symbol = find_symbol_of_type(4u, &type_header);
        declared_symbol = declare_implicit_symbol(&type_header, 1, 0);
        if ( storage_class_seen[0] == 89 )
        {
          if ( compiler_options.dialect && existing_symbol && (*(unsigned char *)(existing_symbol + 8) & 1) == 0 )
            ccm_raw_template_message(str_function_declared_both_extern_an);
          *(unsigned int *)(declared_symbol + 8) |= 1u;
          if ( compiler_options.dialect && scope_kind != 1 )
            ccm_raw_template_message(str_local_static_function_declaratio);
        }
        if ( inline_seen[0] )
          *(unsigned int *)(declared_symbol + 8) |= 0x4000u;
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( initializer_follows() )
          ccm_raw_template_message(str_initializer_invalid_for_extern);
        goto finish_declarator;
      case 'T':
        if ( scope_kind == 1 )
        {
          register_number = global_register_number(&identifier_text);
          if ( register_number < 0 )
          {
            ccm_raw_template_message(str_global_register_not_defined_on_c);
            storage_class = 0;
determine_declaration_storage:
            scratch_value = current_storage_class;
            label_id = 0;
            declared_symbol = ccm_find_internal_symbol(4);
            if ( declared_symbol )
            {
              symbol_view = declared_symbol;
              if ( *(unsigned char *)(declared_symbol + 20) == 1 || *(unsigned char *)(symbol_view + 20) == 100 )
              {
                if ( compiler_options.dialect && *(unsigned char *)(symbol_view + 21) != 1 )
                  scratch_value = *(char *)(symbol_view + 21);
                label_id = *(unsigned int *)(symbol_view + 12);
                copy_words8(previous_type, (unsigned int *)(symbol_view + 24));
                if ( !types_assignable(&type_header, previous_type, compiler_options.dialect != 0) )
                  report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
                if ( compiler_options.dialect )
                {
                  if ( storage_class == 89 && (symbol_view = declared_symbol, (*(unsigned char *)(declared_symbol + 8) & 1) == 0) || cxx_linkage_differs((SdsSymbol *)declared_symbol) )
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
            if ( !declared_symbol || *(unsigned char *)(declared_symbol + 20) != 1 )
              ccm_create_internal_symbol(&declared_symbol, &identifier_text, 8, 1);
            symbol_view = declared_symbol;
            copy_words8((unsigned int *)(declared_symbol + 24), &type_header);
            if ( compiler_options.dialect && current_storage_class != scratch_value )
              *(unsigned char *)(symbol_view + 21) = scratch_value;
            *(unsigned char *)(symbol_view + 20) = 8;
            *(unsigned int *)(symbol_view + 8) &= ~0x20u;
            if ( storage_class == 89 )
              *(unsigned int *)(symbol_view + 8) |= 1u;
            if ( listing_open )
              listing_note_label(&identifier_text, 1);
            cxx_class_with_constructor = compiler_options.dialect && type_base_code(&type_header) == 10 && cxx_class_has_constructor(&type_header);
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
              if ( compiler_options.dialect && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
              {
                if ( !label_id )
                  label_id = ccm_new_internal_name_id();
                *(unsigned int *)(declared_symbol + 12) = label_id;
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
              *(unsigned int *)(declared_symbol + 12) = ccm_new_internal_name_id();
              local_static_label_text = gensym(*(unsigned int *)(declared_symbol + 12));
              add_data_space(data_space_kind, 0, scratch_value, data_space_bytes, local_static_label_text);
            }
            if ( has_initializer )
            {
              CCM1Q_LOW_U16(saved_class_lookup[0]) = -1;
              if ( compiler_options.dialect && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0]) )
              {
                cxx_current_class = (SdsSymbol *)name_lookup_cache[CCM1Q_LOW_I16(name_lookup_cache[0])];
                cxx_copy_lookup_state((void *)(saved_class_lookup), (const void *)(&cxx_class_depth));
                cxx_copy_lookup_state((void *)(&cxx_class_depth), (const void *)(name_lookup_cache));
              }
              initializer_space_kind = data_space_kind;
              if ( cxx_class_with_constructor && ccm_qualifier_test(&type_header, 0x40u, 1u) && scope_kind == 1 )
                redirect_static_initializer_actions(0);
              initializer_result = parse_declaration_initializer(declared_symbol, scope_kind, initializer_flags);
              has_initializers |= initializer_result;
              if ( compiler_options.dialect )
              {
                if ( CCM1Q_LOW_I16(saved_class_lookup[0]) <= 0 )
                {
                  if ( !CCM1Q_LOW_U16(saved_class_lookup[0]) && (unsigned short)cxx_class_depth )
                  {
                    CCM1Q_LOW_U16(cxx_class_depth) = 0;
                    cxx_current_class = 0;
                  }
                }
                else
                {
                  cxx_copy_lookup_state((void *)(&cxx_class_depth), (const void *)(saved_class_lookup));
                  cxx_current_class = (SdsSymbol *)saved_class_lookup[CCM1Q_LOW_I16(saved_class_lookup[0])];
                }
                cxx_queue_declared_object_destructor((SdsSymbol *)declared_symbol, scope_kind);
              }
            }
            else
            {
              if ( ccm_qualifier_test(&type_header, 0x40u, 1u) )
              {
                if ( compiler_options.dialect && !cxx_class_has_constructor(&type_header) )
                  report_error_with_text(str_missing_initializer_for_const, (int)&identifier_text);
                initializer_space_kind = data_space_kind;
                if ( compiler_options.dialect && scope_kind == 1 )
                  redirect_static_initializer_actions(data_space_kind == 4 ? 0x11 : 0);
                data_space_kind = initializer_space_kind;
                if ( initializer_space_kind != 3 )
                  add_data_pad(data_space_kind, object_size);
              }
              if ( compiler_options.dialect )
              {
                if ( cxx_initialize_declared_object((SdsSymbol *)declared_symbol, scope_kind) && scope_kind != 1 )
                  has_initializers = 1;
                if ( derivation_has_kind8(&type_header) )
                  ccm_raw_template_message(str_reference_must_be_initialized);
              }
            }
            goto finish_declarator;
          }
          registers_taken = 0;
          register_number_argument = register_number;
          register_type_class = backend_type_class(&type_header);
          if ( allocate_rule_register(register_type_class, register_number_argument, &identifier_text) < 0 )
          {
            ccm_raw_template_message(str_global_register_of_invalid_type);
            storage_class = 0;
            goto determine_declaration_storage;
          }
          existing_symbol = ccm_find_internal_symbol(4);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol(&declared_symbol, &identifier_text, SDS_SYMBOL_REGISTER_OBJECT, 1);
          symbol_view = declared_symbol;
          copy_words8((unsigned int *)(declared_symbol + 24), &type_header);
          *(unsigned int *)(symbol_view + 4) = register_number;
        }
        else
        {
          if ( class_register_free(&type_header) == -1 )
            storage_class = 0;
check_redefined_symbol:
          existing_symbol = ccm_find_internal_symbol(4);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol(&declared_symbol, &identifier_text, SDS_SYMBOL_FRAME_OBJECT, 1);
          symbol_view = declared_symbol;
          copy_words8((unsigned int *)(declared_symbol + 24), &type_header);
          *(unsigned int *)(symbol_view + 4) = 0;
          *(unsigned int *)(symbol_view + 8) |= 0x100u;
          *(unsigned int *)(symbol_view + 44) = current_block_scope;
          if ( storage_class )
          {
            if ( storage_class == 84 )
              *(unsigned int *)(symbol_view + 8) |= 0x800u;
            else
              *(unsigned int *)(symbol_view + 8) |= 0x1000u;
          }
          if ( !home_frames_off )
            add_local_decl(declared_symbol);
          if ( !initializer_follows() || scope_kind == 1 )
          {
            if ( compiler_options.dialect )
            {
              if ( cxx_initialize_declared_object((SdsSymbol *)declared_symbol, scope_kind) )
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
            if ( warning_enabled(compiler_options.additional_warning_level, unreachable_statement_warning) && scope_kind == 2 )
            {
              ccm_pragma_warning(unreachable_statement_warning);
              scope_kind = 4;
            }
            parse_declaration_initializer(declared_symbol, scope_kind, initializer_flags);
            if ( compiler_options.dialect )
              cxx_queue_declared_object_destructor((SdsSymbol *)declared_symbol, scope_kind);
          }
          object_size = backend_type_size_bytes((SdsTypeHeader *)(declared_symbol + 24));
          if ( scope_kind != 1 )
          {
            while ( ((stack_alignment - 1) & object_size) != 0 )
              ++object_size;
            frame_temporary_bytes += object_size;
          }
        }
finish_declarator:
        next_token_value = next_token();
        if ( next_token_value == TOKEN_COMMA )
          goto read_next_declarator;
        if ( next_token_value != TOKEN_SEMICOLON )
        {
          unget_token();
          ccm_raw_template_message(str_invalid_type_declaration);
        }
finish_declaration:
        if ( compiler_options.dialect && !declarators_seen && next_token_value == TOKEN_SEMICOLON )
        {
          scratch_value = specifier_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
          if ( storage_class_seen[0] == 92 || specifier_type.derivation_count )
          {
report_missing_declaration_name:
            ccm_raw_template_message(str_name_missing_for_declaration);
          }
          else if ( scratch_value != 12 || (declared_symbol = ccm_function_descriptor(&specifier_type), *(unsigned char *)(declared_symbol + 48)) )
          {
            if ( kind_qualifiers && scratch_value != 10 && scratch_value != 12 && scratch_value != 9 )
              goto report_missing_declaration_name;
            if ( storage_class_seen[0] == 89 || storage_class_seen[0] == 77 )
              ccm_raw_template_message(str_static_extern_must_apply_to_obje);
          }
          else
          {
            cxx_promote_anonymous_union_members(scope_kind, storage_class_seen[0], &specifier_type, 0, 0);
          }
        }
        if ( compiler_options.dialect && scope_kind != 1 && next_token_value == TOKEN_SEMICOLON )
          return has_initializers;
        break;
      case '\\':
        existing_symbol = ccm_find_internal_symbol(4);
        if ( existing_symbol && (!compiler_options.dialect || !types_assignable(existing_symbol + 24, &type_header, 1)) )
          report_error_with_text(str_identifier_redefined, (int)&identifier_text);
        if ( listing_open )
          listing_note_label(&identifier_text, 1);
        symbol_view = *ccm_create_internal_symbol(&declared_symbol, &identifier_text, SDS_SYMBOL_TYPEDEF, 1);
        copy_words8((unsigned int *)(symbol_view + 24), &type_header);
        if ( typedef_tag_type(declared_symbol, &type_header) )
          copy_words8(&specifier_type, &type_header);
        goto finish_declarator;
      default:
        if ( compiler_options.dialect && !storage_class && ccm_qualifier_test(&type_header, 0x40u, 1u) && !cxx_explicit_scope )
          effective_storage = 89;
        goto determine_declaration_storage;
    }
  }
}
