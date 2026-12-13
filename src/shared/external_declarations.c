#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "ir_data_actions.h"
#include "symbol_kinds.h"
#include "cxx_parse_state.h"

int peek_token(void);
int next_token(void);
int parse_asm_statement(char, int);
extern int home_frames_off;
unsigned int expect_token(int);
int parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
int report_error_with_text(char *Format, int);
extern char str_valid_only_inside_class[];
extern char str_virtual[];
extern char str_friend[];
extern char current_storage_class;
int ccm_raw_template_message(char *Source);
extern char str_file_scope_identifiers_cannot_be[];
extern char str_templates_must_be_declared_globa[];
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *cxx_complete_class_members(SdsSymbol *);
extern int identifier_pending;
int unget_token(void);
int parse_declared_type(unsigned int *, int, int);
int report_syntax_error(char *Source);
extern char str_skipping_garbage[];
extern char identifier_text;
SdsSymbol *cxx_member_definition(int, int, int, SdsTypeHeader *, unsigned char *);
void cxx_operator_declaration(SdsSymbol *, int, SdsTypeHeader *);
extern int cxx_scope_qualifier;
extern int cxx_explicit_scope;
extern SdsClassLookupState name_lookup_cache;
extern char str_cannot_instantiate_abstract_clas[];
int cxx_is_abstract_class(SdsTypeHeader *, int);
extern char str_type_definition_not_allowed_in_t[];
extern char str_register_storage_class_invalid[];
void cxx_merge_function_defaults(SdsSymbol *, SdsTypeHeader *);
extern char str_missing_explicit_argument_list[];
extern char str_cannot_declare_functions_in_data[];
extern char str_cannot_declare_one_function_insi[];
extern SdsSymbol *cxx_current_class;
int cxx_copy_lookup_state(void *, const void *);
extern SdsClassLookupState cxx_class_depth;
extern char str_extern_function_cannot_be_inl[];
extern SdsSymbol *cxx_function_record;
void cxx_scan_function_for_inline(SdsTypeHeader *, int, int);
char dofunc(SdsTypeHeader *, int, int (*)(int));
int compound_statement(int);
unsigned int mark_parameters(SdsTypeHeader *type_header);
extern char str_inline_applies_only_to_functio[];
extern char str_operator_applies_only_to_funct[];
int header_is_function(SdsTypeHeader *type_header);
int initializer_follows(void);
extern char str_function_declared_both_extern_an[];
extern char str_local_static_function_declaratio[];
int listing_note_label(char *Buffer, int);
extern char listing_open;
extern char str_initializer_invalid_for_extern[];
int global_register_number(const char *name);
extern char str_global_register_not_defined_on_c[];
int ccm_find_internal_symbol(char);
extern char str_type_mismatch_on[];
int types_assignable(unsigned int *target, unsigned int *source, int mode);
extern char str_inconsistent_linkage_for[];
int cxx_linkage_differs(SdsSymbol *);
extern char str_identifier_redefined[];
unsigned int *ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
int type_base_code(unsigned char *);
int cxx_class_has_constructor(const SdsTypeHeader *);
int backend_type_size_bytes(SdsTypeHeader *type_header);
int type_alignment(SdsTypeHeader *type_header);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
int ccm_new_internal_name_id(void);
unsigned char *gensym(unsigned int);
extern int initializer_space_kind;
void redirect_static_initializer_actions(int);
int parse_declaration_initializer(int, int, int);
int cxx_queue_declared_object_destructor(SdsSymbol *, int);
extern char str_missing_initializer_for_const[];
unsigned int add_data_pad(int, int);
int cxx_initialize_declared_object(SdsSymbol *, int);
extern char str_reference_must_be_initialized[];
int derivation_has_kind8(SdsTypeHeader *type_header);
extern int registers_taken;
int backend_type_class(SdsTypeHeader *type_header);
extern char str_global_register_of_invalid_type[];
int allocate_rule_register(char, int, char *Source);
int class_register_free(unsigned char *);
extern int current_block_scope;
SdsAction *add_local_decl(unsigned int);
int ccm_pragma_warning(char *Source);
extern char unreachable_statement_warning[];
unsigned int warning_enabled(unsigned int, const char *, ...);
extern int stack_alignment;
extern int frame_temporary_bytes;
extern char str_invalid_type_declaration[];
extern char str_name_missing_for_declaration[];
extern char str_static_extern_must_apply_to_obje[];
struct SdsNameListBlock;
void cxx_promote_anonymous_union_members(int, int, SdsTypeHeader *, struct SdsNameListBlock *const *, const short *);
int typedef_tag_type(unsigned int *, SdsTypeHeader *type_header);
enum SdsDeclarationScope {
    DECLARATION_FILE_SCOPE = 1,
    DECLARATION_REACHABLE_BLOCK = 2,
    DECLARATION_UNREACHABLE_BLOCK = 4
};

int external_declarations(int scope_kind, char default_storage, int inside_linkage_block, int initializer_flags)
{
  char register_type_class;
  char *static_label_text;
  char *local_static_label_text;
  int initializer_result;
  int register_number_argument;
  SdsTypeHeader specifier_type;
  SdsTypeHeader previous_type;
  int declarators_seen;
  int declarator_has_arguments;
  unsigned char storage_class_seen[4];
  unsigned char inline_seen[4];
  int object_size;
  int data_alignment;
  int symbol_linkage;
  char effective_storage;
  unsigned char linkage_class;
  int data_space_kind;
  int data_space_bytes;
  char storage_class;
  int cxx_class_with_constructor;
  SdsClassLookupState saved_class_lookup;
  int next_token_value;
  int has_initializers;
  SdsSymbol *existing_symbol;
  SdsSymbol *saved_function_record;
  unsigned char *linkage_out;
  SdsTypeHeader type_header;
  signed char kind_qualifiers;
  int defines_type;
  SdsSymbol *member_function;
  unsigned int label_id;
  int has_initializer;
  SdsSymbol *declared_symbol;
  int register_number;
  int no_specifiers;

  has_initializers = 0;
  if ( compiler_options.dialect && scope_kind == DECLARATION_FILE_SCOPE )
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
    if ( scope_kind == DECLARATION_FILE_SCOPE && next_token_value == TOKEN_KEYWORD_ASM )
    {
      next_token();
      parse_asm_statement(0, home_frames_off);
      expect_token(TOKEN_SEMICOLON);
      continue;
    }
    defines_type = parse_type_specifiers(&specifier_type, storage_class_seen, inline_seen, linkage_out);
    kind_qualifiers = specifier_type.kind_qualifiers;
    no_specifiers = !specifier_type.kind_qualifiers && !storage_class_seen[0];
    if ( no_specifiers && scope_kind != DECLARATION_FILE_SCOPE )
      return has_initializers;
    if ( storage_class_seen[0] == TOKEN_KEYWORD_VIRTUAL || storage_class_seen[0] == TOKEN_KEYWORD_FRIEND )
    {
      report_error_with_text(str_valid_only_inside_class, (int)(storage_class_seen[0] == TOKEN_KEYWORD_VIRTUAL ? str_virtual : str_friend));
      storage_class_seen[0] = 0;
    }
    if ( scope_kind == DECLARATION_FILE_SCOPE )
    {
      if ( storage_class_seen[0] == TOKEN_KEYWORD_EXTERN && linkage_class != 1 && peek_token() == TOKEN_LEFT_BRACE )
      {
        next_token();
        has_initializers = external_declarations(DECLARATION_FILE_SCOPE, linkage_class, 1, initializer_flags);
        current_storage_class = default_storage;
        expect_token(TOKEN_RIGHT_BRACE);
        continue;
      }
      if ( storage_class_seen[0] == TOKEN_KEYWORD_AUTO )
      {
        ccm_raw_template_message(str_file_scope_identifiers_cannot_be);
        storage_class_seen[0] = 0;
      }
      if ( !specifier_type.kind_qualifiers )
        specifier_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
    }
    else
    {
      if ( storage_class_seen[0] == TOKEN_KEYWORD_TEMPLATE )
        ccm_raw_template_message(str_templates_must_be_declared_globa);
      if ( !specifier_type.kind_qualifiers )
        specifier_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT | CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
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
          int base_kind = specifier_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
          if ( base_kind == CCM1Q_TYPE_KIND_STRUCT || base_kind == CCM1Q_TYPE_KIND_UNION )
          {
            cxx_complete_class_members((SdsSymbol *)ccm_function_descriptor(&specifier_type));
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
    declarator_has_arguments = parse_declared_type((unsigned int *)&specifier_type, (int)&type_header, 5);
    if ( no_specifiers && !identifier_text && scope_kind == DECLARATION_FILE_SCOPE )
    {
      report_syntax_error(str_skipping_garbage);
      continue;
    }
    member_function = 0;
    if ( compiler_options.dialect )
    {
      if ( cxx_explicit_scope && name_lookup_cache.depth )
      {
        member_function = cxx_member_definition(scope_kind, storage_class_seen[0], kind_qualifiers, &type_header, inline_seen);
        storage_class_seen[0] = 0;
      }
      else
      {
        if ( inline_seen[0] && !storage_class_seen[0] )
        {
          storage_class = TOKEN_KEYWORD_STATIC;
          storage_class_seen[0] = TOKEN_KEYWORD_STATIC;
        }
        if ( cxx_scope_qualifier )
          cxx_operator_declaration(0, storage_class_seen[0], &type_header);
      }
    }
    if ( header_is_function(&type_header) )
    {
      if ( compiler_options.dialect && cxx_is_abstract_class(&type_header, 1) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( storage_class != TOKEN_KEYWORD_TYPEDEF )
      {
        if ( compiler_options.dialect && defines_type )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( storage_class == TOKEN_KEYWORD_REGISTER && scope_kind == DECLARATION_FILE_SCOPE )
        {
          ccm_raw_template_message(str_register_storage_class_invalid);
          storage_class = 0;
        }
        if ( compiler_options.dialect )
        {
          if ( cxx_explicit_scope && name_lookup_cache.depth )
            cxx_merge_function_defaults(name_lookup_cache.scopes[name_lookup_cache.depth - 1], &type_header);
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
          if ( scope_kind != DECLARATION_FILE_SCOPE )
          {
            ccm_raw_template_message(str_cannot_declare_one_function_insi);
            storage_class = 0;
          }
          declared_symbol = 0;
          if ( (!storage_class || storage_class == TOKEN_KEYWORD_EXTERN) && (!compiler_options.dialect || !cxx_explicit_scope || !name_lookup_cache.depth) )
          {
            declared_symbol = find_symbol_of_type(SDS_LOOKUP_AT_OR_ABOVE_FLOOR, &type_header);
            if ( declared_symbol )
            {
              if ( (declared_symbol->flags & SDS_SYMBOL_INTERNAL_LINKAGE) != 0 )
                storage_class = TOKEN_KEYWORD_STATIC;
            }
          }
          if ( compiler_options.dialect && cxx_explicit_scope && name_lookup_cache.depth )
          {
            cxx_current_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
            cxx_copy_lookup_state(&cxx_class_depth, &name_lookup_cache);
          }
          if ( inline_seen[0] && storage_class == TOKEN_KEYWORD_EXTERN )
          {
            ccm_raw_template_message(str_extern_function_cannot_be_inl);
            inline_seen[0] = 0;
          }
          saved_function_record = cxx_function_record;
          cxx_function_record = member_function;
          if ( inline_seen[0]
            || cxx_function_record && (cxx_function_record->flags & SDS_SYMBOL_INLINE) != 0
            || declared_symbol && (declared_symbol->flags & SDS_SYMBOL_INLINE) != 0 )
          {
            cxx_scan_function_for_inline(&type_header, storage_class, 1);
          }
          else
          {
            dofunc(&type_header, storage_class, compound_statement);
          }
          cxx_function_record = saved_function_record;
          if ( compiler_options.dialect && cxx_class_depth.depth )
          {
            cxx_class_depth.depth = 0;
            cxx_current_class = 0;
          }
          ++declarators_seen;
          goto finish_declaration;
        }
        storage_class = TOKEN_KEYWORD_EXTERN;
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
    if ( storage_class || scope_kind == DECLARATION_FILE_SCOPE )
      effective_storage = storage_class;
    else
      effective_storage = TOKEN_KEYWORD_AUTO;
    switch ( effective_storage )
    {
      case TOKEN_KEYWORD_AUTO:
        goto check_redefined_symbol;
      case TOKEN_KEYWORD_EXTERN:
        if ( scope_kind == DECLARATION_FILE_SCOPE && storage_class_seen[0] == TOKEN_KEYWORD_EXTERN && !header_is_function(&type_header) && initializer_follows() )
        {
          storage_class = 0;
          goto determine_declaration_storage;
        }
        if ( storage_class_seen[0] == TOKEN_KEYWORD_STATIC )
          existing_symbol = find_symbol_of_type(SDS_LOOKUP_AT_OR_ABOVE_FLOOR, &type_header);
        declared_symbol = declare_implicit_symbol(&type_header, 1, 0);
        if ( storage_class_seen[0] == TOKEN_KEYWORD_STATIC )
        {
          if ( compiler_options.dialect && existing_symbol && (existing_symbol->flags & SDS_SYMBOL_INTERNAL_LINKAGE) == 0 )
            ccm_raw_template_message(str_function_declared_both_extern_an);
          declared_symbol->flags |= SDS_SYMBOL_INTERNAL_LINKAGE;
          if ( compiler_options.dialect && scope_kind != DECLARATION_FILE_SCOPE )
            ccm_raw_template_message(str_local_static_function_declaratio);
        }
        if ( inline_seen[0] )
          declared_symbol->flags |= SDS_SYMBOL_INLINE;
        if ( listing_open )
          listing_note_label(&identifier_text, 0);
        if ( initializer_follows() )
          ccm_raw_template_message(str_initializer_invalid_for_extern);
        goto finish_declarator;
      case TOKEN_KEYWORD_REGISTER:
        if ( scope_kind == DECLARATION_FILE_SCOPE )
        {
          register_number = global_register_number(&identifier_text);
          if ( register_number < 0 )
          {
            ccm_raw_template_message(str_global_register_not_defined_on_c);
            storage_class = 0;
determine_declaration_storage:
            symbol_linkage = current_storage_class;
            label_id = 0;
            declared_symbol = (SdsSymbol *)ccm_find_internal_symbol(SDS_LOOKUP_AT_OR_ABOVE_FLOOR);
            if ( declared_symbol )
            {
              if ( declared_symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION || declared_symbol->record_class == SDS_SYMBOL_OVERLOAD_SET )
              {
                if ( compiler_options.dialect && declared_symbol->declared_linkage != 1 )
                  symbol_linkage = declared_symbol->declared_linkage;
                label_id = declared_symbol->generated_label;
                previous_type = declared_symbol->type_header;
                if ( !types_assignable((unsigned int *)&type_header, (unsigned int *)&previous_type, compiler_options.dialect != 0) )
                  report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
                if ( compiler_options.dialect )
                {
                  if ( (storage_class == TOKEN_KEYWORD_STATIC
                      && !(declared_symbol->flags & SDS_SYMBOL_INTERNAL_LINKAGE))
                    || cxx_linkage_differs(declared_symbol) )
                    report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
                }
              }
              else
              {
                report_error_with_text(str_identifier_redefined, (int)&identifier_text);
              }
            }
            if ( !storage_class && effective_storage == TOKEN_KEYWORD_STATIC && !declared_symbol )
              storage_class = TOKEN_KEYWORD_STATIC;
            if ( !declared_symbol || declared_symbol->record_class != SDS_SYMBOL_EXTERNAL_DECLARATION )
              ccm_create_internal_symbol((unsigned int *)&declared_symbol, &identifier_text, SDS_SYMBOL_DEFINITION, 1);
            declared_symbol->type_header = type_header;
            if ( compiler_options.dialect && current_storage_class != symbol_linkage )
              declared_symbol->declared_linkage = symbol_linkage;
            declared_symbol->record_class = SDS_SYMBOL_DEFINITION;
            declared_symbol->flags &= ~SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
            if ( storage_class == TOKEN_KEYWORD_STATIC )
              declared_symbol->flags |= SDS_SYMBOL_INTERNAL_LINKAGE;
            if ( listing_open )
              listing_note_label(&identifier_text, 1);
            cxx_class_with_constructor = compiler_options.dialect && type_base_code((unsigned char *)&type_header) == CCM1Q_TYPE_KIND_STRUCT && cxx_class_has_constructor(&type_header);
            has_initializer = initializer_follows();
            if ( !has_initializer || cxx_class_with_constructor )
              object_size = backend_type_size_bytes(&type_header);
            data_alignment = type_alignment(&type_header);
            if ( !ccm_qualifier_test(&type_header, CCM1Q_TYPE_CONST, 1u) || cxx_class_with_constructor )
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
            if ( scope_kind == DECLARATION_FILE_SCOPE )
            {
              if ( compiler_options.dialect && cxx_explicit_scope && name_lookup_cache.depth )
              {
                if ( !label_id )
                  label_id = ccm_new_internal_name_id();
                declared_symbol->generated_label = label_id;
                static_label_text = (char *)gensym(label_id);
                add_data_space(data_space_kind, 0, data_alignment, data_space_bytes, static_label_text);
              }
              else
              {
                add_data_space(data_space_kind, storage_class != TOKEN_KEYWORD_STATIC, data_alignment, data_space_bytes, &identifier_text);
              }
            }
            else
            {
              declared_symbol->generated_label = ccm_new_internal_name_id();
              local_static_label_text = (char *)gensym(declared_symbol->generated_label);
              add_data_space(data_space_kind, 0, data_alignment, data_space_bytes, local_static_label_text);
            }
            if ( has_initializer )
            {
              saved_class_lookup.depth = -1;
              if ( compiler_options.dialect && cxx_explicit_scope && name_lookup_cache.depth )
              {
                cxx_current_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
                cxx_copy_lookup_state(&saved_class_lookup, &cxx_class_depth);
                cxx_copy_lookup_state(&cxx_class_depth, &name_lookup_cache);
              }
              initializer_space_kind = data_space_kind;
              if ( cxx_class_with_constructor && ccm_qualifier_test(&type_header, CCM1Q_TYPE_CONST, 1u) && scope_kind == DECLARATION_FILE_SCOPE )
                redirect_static_initializer_actions(0);
              initializer_result = parse_declaration_initializer((int)declared_symbol, scope_kind, initializer_flags);
              has_initializers |= initializer_result;
              if ( compiler_options.dialect )
              {
                if ( saved_class_lookup.depth <= 0 )
                {
                  if ( !saved_class_lookup.depth && cxx_class_depth.depth )
                  {
                    cxx_class_depth.depth = 0;
                    cxx_current_class = 0;
                  }
                }
                else
                {
                  cxx_copy_lookup_state(&cxx_class_depth, &saved_class_lookup);
                  cxx_current_class = saved_class_lookup.scopes[saved_class_lookup.depth - 1];
                }
                cxx_queue_declared_object_destructor(declared_symbol, scope_kind);
              }
            }
            else
            {
              if ( ccm_qualifier_test(&type_header, CCM1Q_TYPE_CONST, 1u) )
              {
                if ( compiler_options.dialect && !cxx_class_has_constructor(&type_header) )
                  report_error_with_text(str_missing_initializer_for_const, (int)&identifier_text);
                initializer_space_kind = data_space_kind;
                if ( compiler_options.dialect && scope_kind == DECLARATION_FILE_SCOPE )
                  redirect_static_initializer_actions(data_space_kind == 4 ? 0x11 : 0);
                data_space_kind = initializer_space_kind;
                if ( initializer_space_kind != 3 )
                  add_data_pad(data_space_kind, object_size);
              }
              if ( compiler_options.dialect )
              {
                if ( cxx_initialize_declared_object(declared_symbol, scope_kind) && scope_kind != DECLARATION_FILE_SCOPE )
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
          existing_symbol = (SdsSymbol *)ccm_find_internal_symbol(SDS_LOOKUP_AT_OR_ABOVE_FLOOR);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol((unsigned int *)&declared_symbol, &identifier_text, SDS_SYMBOL_REGISTER_OBJECT, 1);
          declared_symbol->type_header = type_header;
          declared_symbol->payload = register_number;
        }
        else
        {
          if ( class_register_free((unsigned char *)&type_header) == -1 )
            storage_class = 0;
check_redefined_symbol:
          existing_symbol = (SdsSymbol *)ccm_find_internal_symbol(SDS_LOOKUP_AT_OR_ABOVE_FLOOR);
          if ( existing_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          ccm_create_internal_symbol((unsigned int *)&declared_symbol, &identifier_text, SDS_SYMBOL_FRAME_OBJECT, 1);
          declared_symbol->type_header = type_header;
          declared_symbol->payload = 0;
          declared_symbol->flags |= SDS_SYMBOL_LOCAL_OBJECT;
          declared_symbol->declaration_block_scope = current_block_scope;
          if ( storage_class )
          {
            if ( storage_class == TOKEN_KEYWORD_REGISTER )
              declared_symbol->flags |= SDS_SYMBOL_PREFER_REGISTER;
            else
              declared_symbol->flags |= SDS_SYMBOL_EXPLICIT_AUTO;
          }
          if ( !home_frames_off )
            add_local_decl((unsigned int)declared_symbol);
          if ( !initializer_follows() || scope_kind == DECLARATION_FILE_SCOPE )
          {
            if ( compiler_options.dialect )
            {
              if ( cxx_initialize_declared_object(declared_symbol, scope_kind) )
                has_initializers = 1;
              if ( ccm_qualifier_test(&type_header, CCM1Q_TYPE_CONST, 1u) && !cxx_class_has_constructor(&type_header) )
                report_error_with_text(str_missing_initializer_for_const, (int)&identifier_text);
              if ( derivation_has_kind8(&type_header) )
                ccm_raw_template_message(str_reference_must_be_initialized);
            }
          }
          else
          {
            has_initializers = 1;
            if ( warning_enabled(compiler_options.additional_warning_level, unreachable_statement_warning) && scope_kind == DECLARATION_REACHABLE_BLOCK )
            {
              ccm_pragma_warning(unreachable_statement_warning);
              scope_kind = DECLARATION_UNREACHABLE_BLOCK;
            }
            parse_declaration_initializer((int)declared_symbol, scope_kind, initializer_flags);
            if ( compiler_options.dialect )
              cxx_queue_declared_object_destructor(declared_symbol, scope_kind);
          }
          object_size = backend_type_size_bytes(&declared_symbol->type_header);
          if ( scope_kind != DECLARATION_FILE_SCOPE )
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
          int base_kind = specifier_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
          if ( storage_class_seen[0] == TOKEN_KEYWORD_TYPEDEF || specifier_type.derivation_count )
          {
report_missing_declaration_name:
            ccm_raw_template_message(str_name_missing_for_declaration);
          }
          else if ( base_kind != CCM1Q_TYPE_KIND_UNION || ((SdsSymbol *)ccm_function_descriptor(&specifier_type))->name[0] )
          {
            if ( kind_qualifiers && base_kind != CCM1Q_TYPE_KIND_STRUCT && base_kind != CCM1Q_TYPE_KIND_UNION && base_kind != CCM1Q_TYPE_KIND_ENUM )
              goto report_missing_declaration_name;
            if ( storage_class_seen[0] == TOKEN_KEYWORD_STATIC || storage_class_seen[0] == TOKEN_KEYWORD_EXTERN )
              ccm_raw_template_message(str_static_extern_must_apply_to_obje);
          }
          else
          {
            cxx_promote_anonymous_union_members(scope_kind, storage_class_seen[0], &specifier_type, 0, 0);
          }
        }
        if ( compiler_options.dialect && scope_kind != DECLARATION_FILE_SCOPE && next_token_value == TOKEN_SEMICOLON )
          return has_initializers;
        break;
      case TOKEN_KEYWORD_TYPEDEF:
        existing_symbol = (SdsSymbol *)ccm_find_internal_symbol(SDS_LOOKUP_AT_OR_ABOVE_FLOOR);
        if ( existing_symbol && (!compiler_options.dialect || !types_assignable((unsigned int *)&existing_symbol->type_header, (unsigned int *)&type_header, 1)) )
          report_error_with_text(str_identifier_redefined, (int)&identifier_text);
        if ( listing_open )
          listing_note_label(&identifier_text, 1);
        ccm_create_internal_symbol((unsigned int *)&declared_symbol, &identifier_text, SDS_SYMBOL_TYPEDEF, 1);
        declared_symbol->type_header = type_header;
        if ( typedef_tag_type((unsigned int *)declared_symbol, &type_header) )
          specifier_type = type_header;
        goto finish_declarator;
      default:
        if ( compiler_options.dialect && !storage_class && ccm_qualifier_test(&type_header, CCM1Q_TYPE_CONST, 1u) && !cxx_explicit_scope )
          effective_storage = TOKEN_KEYWORD_STATIC;
        goto determine_declaration_storage;
    }
  }
}
