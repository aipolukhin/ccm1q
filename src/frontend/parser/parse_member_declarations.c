#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int cxx_base_classes;
extern int cxx_base_flags;
extern int __cdecl cxx_parse_base_classes(SdsSymbol *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_base_class_illegal_for_union[];
extern char str_maximum_class_nesting_level_exce[];
extern int cxx_class_depth;
extern SdsNameListBlock *cxx_class_scopes[16];
extern SdsSymbol *cxx_current_class;
extern int cxx_class_flags;
extern int cxx_pending_names;
extern int cxx_pending_names_count;
extern int cxx_class_stack[16];
extern int __cdecl cxx_member_access_specifier(int *);
extern int member_access_current;
extern int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
extern void __cdecl cxx_access_declaration(SdsSymbol *, int);
extern char str_access_declaration_must_be_follo[];
extern int next_token();
extern int identifier_pending;
extern int cxx_explicit_scope;
extern int name_lookup_cache[];
extern int cxx_access_scope_found;
extern int cxx_access_scope_kind;
extern int cxx_access_scope_names[17];
extern int peek_token();
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *, int);
extern int cxx_access_symbol;
extern int cxx_access_class;
extern int cxx_access_flags;
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern void __cdecl cxx_pop_matching_pending_name(SdsNameListBlock *);
extern int cxx_is_type_after_paren(void);
extern char str_invalid_storage_class_for_member[];
extern char str_members_do_not_take_storage_clas[];
extern char member_storage_class;
extern char str_type_definition_not_allowed_in_t[];
extern void __cdecl cxx_declare_nested_type(SdsTypeHeader *type_header, int);
extern SdsSymbol * __cdecl cxx_add_friend(SdsSymbol *, SdsTypeHeader *);
extern void __cdecl flush_bit_fields(SdsSymbol **first_member, int *byte_count,
                                     signed char *used_bits, int allocation_mode);
extern int allocation_size;
extern void __cdecl cxx_promote_anonymous_union_members(int, int, SdsTypeHeader *, SdsNameListBlock *const *, const short *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int cxx_destructor_seen;
extern int __cdecl make_tagged_type(int, int);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char identifier_text;
extern int __cdecl parse_declared_type(unsigned int *, int, int);
extern char str_qualifier_not_allowed_in_me[];
extern int cxx_qualifier_allowed(void);
extern int __cdecl report_syntax_error(char *Source);
extern char str_skipping_garbage_3[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_members_cannot_be_functions[];
extern char str_cannot_instantiate_abstract_clas[];
extern int __cdecl cxx_is_abstract_class(SdsTypeHeader *, int);
extern char str_decl_specifier_missing_for_non_f[];
extern char str_inline_applies_only_to_functio[];
extern char str_operator_applies_only_to_funct[];
extern char str_operator_new[];
extern char str_operator_delete[];
extern int cxx_scope_qualifier;
extern char str_virtual_applies_only_to_function[];
extern char str_friend_applies_only_to_functions[];
extern char str_union_may_not_have_static_data_m[];
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_member_has_same_name_as_class[];
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int __cdecl typedef_tag_type(unsigned int *, SdsTypeHeader *type_header);
extern char str_static_members_not_allowed_for_l[];
extern int scope_stack_top;
extern int __cdecl add_member_symbol(SdsSymbol *, SdsTypeHeader *, int);
extern int __cdecl type_base_code(unsigned char *);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern void __cdecl cxx_check_union_member(SdsTypeHeader *);
extern char *__cdecl backend_save_operand_text(char *Source);
extern unsigned char *__cdecl parse_nested(int, int);
extern unsigned char *__cdecl decay_operand(unsigned char *);
extern char str_field_width_must_be_positive[];
extern char str_field_width_must_be_integral_con[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern int __cdecl report_error_with_value(char *Format, int);
extern char str_field_width_must_be_less_than[];
extern short int_type_width;
extern char str_only_integer_and_unsigned_fields[];
extern void __cdecl declare_bit_field(SdsSymbol **first_member, int *byte_count, signed char *used_bits,
                                      int allocation_mode, SdsSymbol *owner_record,
                                      SdsTypeHeader *member_type, int width, int member_flags);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *type_header);
extern char str_union_may_not_have_virtual_funct[];
extern int __cdecl cxx_declare_member_function(char, char, SdsTypeHeader *, int, int, char);
extern int unget_token();
extern int __cdecl expect_token(int);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern unsigned int __cdecl set_derivation_at(SdsTypeHeader *, unsigned int, int, int);
extern int cxx_lookup_pending;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int __cdecl begin_parameter_scope(SdsSymbol *);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *);
extern void __cdecl cxx_complete_virtual_class_layout(SdsSymbol *);
extern SdsSymbol *__cdecl cxx_check_class_initialization(SdsSymbol *, int);
extern int cxx_class_pending_names;
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern SdsTypeHeader signed_char_type_header;
extern const char *__cdecl aggregate_kind_text(int allocation_mode);
extern char str_invalid_empty[];
int __cdecl parse_member_declarations(int allocation_mode, SdsSymbol *struct_record, int friend_list, int private_by_default, int base_list);

int __cdecl parse_member_declarations(int allocation_mode, SdsSymbol *struct_record, int friend_list, int private_by_default, int base_list)
{
  unsigned char *field_width_expression;
  int result;
  const char *aggregate_text;
  char *saved_identifier_text;
  SdsTypeHeader implicit_destructor_type;
  int saved_lookup_pending;
  int parameter_scope;
  SdsTypeHeader class_object_type;
  SdsSymbol *record_view;
  SdsTypeHeader source;
  int scope_index;
  SdsNameListBlock *saved_class_scopes[16];
  short saved_scope_counts[16];
  SdsTypeHeader destination;
  char *saved_operand_text;
  int member_storage;
  int inline_flag;
  int member_access_flags;
  int untyped_declarator;
  int saved_base_classes;
  int saved_base_flags;
  SdsSymbol *pending_bit_fields;
  int aggregate_kind;
  int after_declarator_token;
  int scratch_index;
  int member_symbol;
  SdsTypeHeader member_type;
  SdsSymbol *saved_class_record;
  SdsTypeHeader *type_header;
  int created_symbol;
  int saved_class_flags;
  int field_width;
  int member_offset;
  signed char bit_field_bits[4];
  int defines_type;
  int saved_pending_names;

  bit_field_bits[0] = 0;
  member_access_flags = 0;
  pending_bit_fields = 0;
  if ( compiler_options.dialect )
  {
    saved_base_classes = cxx_base_classes;
    saved_base_flags = cxx_base_flags;
    if ( base_list )
    {
      cxx_base_classes = cxx_parse_base_classes(struct_record, private_by_default);
      if ( allocation_mode == 6 )
        ccm_raw_template_message(str_base_class_illegal_for_union);
    }
    else
    {
      cxx_base_flags = 0;
      cxx_base_classes = 0;
    }
    if ( (short)cxx_class_depth == 16 )
    {
      ccm_raw_template_message(str_maximum_class_nesting_level_exce);
      CCM1Q_LOW_U16(cxx_class_depth) = 15;
    }
    else if ( (unsigned short)cxx_class_depth )
    {
      struct_record->flags |= 0x2000u;
    }
    else
    {
      for ( scratch_index = 0; scratch_index < 16; ++scratch_index )
        cxx_class_scopes[scratch_index] = 0;
    }
    saved_class_record = cxx_current_class;
    saved_class_flags = cxx_class_flags;
    saved_pending_names = cxx_pending_names;
    cxx_current_class = struct_record;
    cxx_pending_names = 0;
    cxx_pending_names_count = 1;
    cxx_class_stack[(short)cxx_class_depth] = (int)struct_record;
    CCM1Q_LOW_U16(cxx_class_depth) = cxx_class_depth + 1;
    if ( private_by_default )
      member_access_flags = 2048;
    cxx_member_access_specifier(&member_access_flags);
  }
  while ( peek_token() != TOKEN_RIGHT_BRACE )
  {
    if ( compiler_options.dialect )
    {
      for ( scope_index = 0; scope_index < 16; ++scope_index )
      {
        saved_class_scopes[scope_index] = cxx_class_scopes[scope_index];
        if ( saved_class_scopes[scope_index] )
          saved_scope_counts[scope_index] = saved_class_scopes[scope_index]->count;
        else
          saved_scope_counts[scope_index] = 0;
      }
    }
    member_access_current = member_access_flags;
    defines_type = parse_type_specifiers(&destination, &member_storage, &inline_flag, 0);
    if ( compiler_options.dialect
      && base_list
      && !(unsigned char)member_storage
      && !(unsigned char)inline_flag
      && (!destination.kind_qualifiers && identifier_pending && cxx_explicit_scope && CCM1Q_LOW_U16(name_lookup_cache[0])
       || destination.kind_qualifiers && cxx_access_scope_found && cxx_access_scope_kind && CCM1Q_LOW_U16(cxx_access_scope_names[0]) && peek_token() == TOKEN_SEMICOLON) )
    {
      cxx_access_declaration(struct_record, member_access_flags);
      if ( next_token() != TOKEN_SEMICOLON )
        ccm_raw_template_message(str_access_declaration_must_be_follo);
      goto read_member_access_specifier;
    }
    untyped_declarator = 0;
    if ( compiler_options.dialect && cxx_access_scope_found && cxx_access_scope_kind )
      cxx_check_member_access((SdsSymbol *)cxx_access_symbol, 1, (SdsSymbol *)cxx_access_scope_names[CCM1Q_LOW_I16(cxx_access_scope_names[0])], (SdsTypeHeader *)cxx_access_class, cxx_access_flags, 0, 0);
    if ( compiler_options.dialect
      && cxx_access_scope_found
      && !cxx_access_scope_kind
      && (!(unsigned char)member_storage || (char)member_storage == 89 || (char)member_storage == 126)
      && peek_token() == TOKEN_LEFT_PAREN
      && !cxx_is_type_after_paren() )
    {
      identifier_pending = 1;
      cxx_explicit_scope = 0;
      cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(&cxx_class_depth));
      untyped_declarator = 1;
      destination.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      destination.derivation_count = 0;
      cxx_pop_matching_pending_name((SdsNameListBlock *)cxx_pending_names);
    }
    if ( !destination.kind_qualifiers && (!(unsigned char)member_storage || (char)member_storage == 126 || (char)member_storage == 115) )
    {
      if ( !compiler_options.dialect )
        break;
      untyped_declarator = 1;
    }
    if ( (unsigned char)member_storage && (!compiler_options.dialect || (char)member_storage != 89 && (char)member_storage != 92 && (char)member_storage != 115 && (char)member_storage != 126) )
    {
      ccm_raw_template_message(&str_invalid_storage_class_for_member[(str_members_do_not_take_storage_clas - str_invalid_storage_class_for_member) & ((compiler_options.dialect != 0) - 1)]);
      CCM1Q_LOW_U8(member_storage) = 0;
    }
    member_storage_class = member_storage;
    if ( !destination.kind_qualifiers )
      destination.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    if ( compiler_options.dialect )
    {
      if ( (char)member_storage != 92 && !destination.derivation_count )
      {
        aggregate_kind = destination.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
        if ( aggregate_kind == 10 || aggregate_kind == 12 || aggregate_kind == 9 )
        {
          if ( defines_type )
          {
            if ( (char)member_storage == 115 )
              ccm_raw_template_message(str_type_definition_not_allowed_in_t);
            else
              cxx_declare_nested_type(&destination, 0);
          }
          if ( peek_token() == TOKEN_SEMICOLON )
          {
            next_token();
            if ( aggregate_kind != 12 || (member_symbol = ccm_function_descriptor(&destination), *(unsigned char *)(member_symbol + 48)) )
            {
              if ( (char)member_storage == 115 )
                friend_list = (int)cxx_add_friend((SdsSymbol *)friend_list, &destination);
            }
            else
            {
              flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, 6);
              cxx_promote_anonymous_union_members(allocation_mode, (char)member_storage, &destination, saved_class_scopes, saved_scope_counts);
            }
            goto read_member_access_specifier;
          }
        }
      }
    }
    while ( 1 )
    {
      if ( untyped_declarator && peek_token() == TOKEN_TILDE )
      {
        ++untyped_declarator;
        cxx_destructor_seen = 1;
        next_token();
      }
      if ( (unsigned char)member_storage || untyped_declarator || peek_token() != TOKEN_COLON )
      {
        if ( untyped_declarator )
        {
          destination.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
          destination.derivation_count = 0;
          if ( untyped_declarator == 1 && identifier_pending && !lib_strcmp(struct_record->name, &identifier_text) )
          {
            make_tagged_type((int)&destination, (int)struct_record);
            make_pointer_type(&destination, &destination);
          }
        }
        parse_declared_type(&destination, (int)&member_type, 1);
        if ( cxx_explicit_scope && (char)member_storage != 115 && !cxx_qualifier_allowed() )
          ccm_raw_template_message(str_qualifier_not_allowed_in_me);
        if ( !identifier_text )
        {
          if ( untyped_declarator )
          {
            report_syntax_error(str_skipping_garbage_3);
            goto read_member_access_specifier;
          }
          goto read_member_separator;
        }
      }
      else
      {
        identifier_text = 0;
        copy_words8(&member_type, &destination);
      }
      if ( !header_is_function(&member_type) )
        goto finish_member_type;
      if ( !compiler_options.dialect )
      {
        ccm_raw_template_message(str_members_cannot_be_functions);
finish_member_type:
        if ( compiler_options.dialect && cxx_is_abstract_class(&member_type, 0) )
          ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
        if ( untyped_declarator )
          ccm_raw_template_message(str_decl_specifier_missing_for_non_f);
        if ( (unsigned char)inline_flag )
          ccm_raw_template_message(str_inline_applies_only_to_functio);
        if ( cxx_scope_qualifier )
        {
          ccm_raw_template_message(str_operator_applies_only_to_funct);
          if ( !lib_strcmp(&identifier_text, str_operator_new) || !lib_strcmp(&identifier_text, str_operator_delete) )
            identifier_text = 79;
        }
        if ( (char)member_storage == 126 )
          ccm_raw_template_message(str_virtual_applies_only_to_function);
        if ( (char)member_storage == 115 )
          ccm_raw_template_message(str_friend_applies_only_to_functions);
        if ( (char)member_storage == 89 && allocation_mode == 6 )
        {
          CCM1Q_LOW_U8(member_storage) = 0;
          ccm_raw_template_message(str_union_may_not_have_static_data_m);
        }
        if ( (char)member_storage == 92 )
        {
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          if ( !lib_strcmp(struct_record->name, &identifier_text) )
            report_error_with_text(str_member_has_same_name_as_class, (int)&identifier_text);
          created_symbol = *ccm_create_internal_symbol(&member_symbol, &identifier_text, SDS_SYMBOL_TYPEDEF, 0);
          copy_words8((unsigned int *)(created_symbol + 24), &member_type);
          if ( typedef_tag_type((unsigned int *)member_symbol, &member_type) )
            copy_words8(&destination, &member_type);
          cxx_declare_nested_type(&member_type, 2);
          if ( member_access_flags )
            *(unsigned int *)(member_symbol + 8) |= member_access_flags;
        }
        else if ( (char)member_storage == 89 )
        {
          if ( !lib_strcmp(struct_record->name, &identifier_text) )
            report_error_with_text(str_member_has_same_name_as_class, (int)&identifier_text);
          if ( *(unsigned short *)(scope_stack_top + 2) )
            ccm_raw_template_message(str_static_members_not_allowed_for_l);
          member_symbol = add_member_symbol(struct_record, &member_type, member_access_flags);
          *(unsigned int *)(member_symbol + 8) |= 0x2000000u;
        }
        else
        {
          scratch_index = type_base_code(&member_type);
          if ( scratch_index == 10 || scratch_index == 768 )
          {
            copy_words8(&source, &member_type);
            while ( scratch_index == 768 )
            {
              ccm_header_base_step(&source, &source);
              scratch_index = type_base_code(&source);
            }
            if ( scratch_index == 10 )
            {
              member_symbol = (int)complete_struct_descriptor(&source);
              created_symbol = member_symbol;
              if ( !*(unsigned int *)(member_symbol + 4) )
              {
                make_pointer_type(&member_type, &source);
                copy_words8(&member_type, &source);
              }
            }
            if ( compiler_options.dialect && allocation_mode == 6 && type_base_code(&source) == 10 )
              cxx_check_union_member(&source);
          }
          after_declarator_token = peek_token();
          if ( after_declarator_token != TOKEN_COLON || allocation_mode == 6 )
            flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode);
          if ( after_declarator_token == TOKEN_COLON )
          {
            next_token();
            saved_operand_text = backend_save_operand_text(&identifier_text);
            field_width = 1;
            field_width_expression = parse_nested(1, 0);
            member_symbol = (int)decay_operand(field_width_expression);
            type_header = (SdsTypeHeader *)member_symbol;
            if ( *(unsigned char *)(member_symbol + 10) == 8 && ccm_header_is_integer(type_header) )
            {
              if ( (int)type_header[3].derivation_table >= 0 )
                field_width = (int)type_header[3].derivation_table;
              else
                ccm_raw_template_message(str_field_width_must_be_positive);
            }
            else
            {
              ccm_raw_template_message(str_field_width_must_be_integral_con);
            }
            ccm_restore_diagnostic_text(&identifier_text, saved_operand_text);
            if ( 8 * int_type_width < field_width )
            {
              report_error_with_value(str_field_width_must_be_less_than, 8 * int_type_width);
              field_width = 1;
            }
            if ( !ccm_header_is_integer(&member_type) )
            {
              ccm_raw_template_message(str_only_integer_and_unsigned_fields);
              member_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
              member_type.derivation_count = 0;
            }
            if ( (member_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM )
            {
              member_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
              member_type.derivation_count = 0;
            }
            declare_bit_field(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode, struct_record, &member_type, field_width, member_access_flags);
          }
          else
          {
            member_offset = allocate_member_offset(&allocation_size, &member_type, allocation_mode, 0);
            member_symbol = add_member_symbol(struct_record, &member_type, member_access_flags);
            *(unsigned int *)(member_symbol + 4) = member_offset;
          }
        }
        goto read_member_separator;
      }
      if ( cxx_is_abstract_class(&member_type, 1) )
        ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
      if ( (char)member_storage == 92 )
      {
        mark_parameters(&member_type);
        goto finish_member_type;
      }
      if ( (char)member_storage == 126 && allocation_mode == 6 )
      {
        ccm_raw_template_message(str_union_may_not_have_virtual_funct);
        CCM1Q_LOW_U8(member_storage) = 0;
      }
      if ( cxx_declare_member_function(member_storage, inline_flag, &member_type, untyped_declarator, member_access_flags, 1) )
        break;
      if ( untyped_declarator == 2 )
        untyped_declarator = 1;
read_member_separator:
      if ( next_token() != TOKEN_COMMA )
      {
        if ( identifier_pending )
          identifier_pending = 0;
        else
          unget_token();
        expect_token(TOKEN_SEMICOLON);
        goto read_member_access_specifier;
      }
    }
    if ( next_token() != TOKEN_SEMICOLON )
      unget_token();
read_member_access_specifier:
    if ( compiler_options.dialect )
      cxx_member_access_specifier(&member_access_flags);
  }
  flush_bit_fields(&pending_bit_fields, &allocation_size, bit_field_bits, allocation_mode);
  result = compiler_options.dialect;
  if ( compiler_options.dialect )
  {
    record_view = struct_record;
    if ( (struct_record->record_class == SDS_SYMBOL_STRUCT_TAG || record_view->record_class == SDS_SYMBOL_UNION_TAG) && (record_view->flags & 0x400) == 0 )
    {
      /* Build the type header for the enclosing aggregate. */
      class_object_type.kind_qualifiers = struct_record->record_class == SDS_SYMBOL_STRUCT_TAG ? 10 : 12;
      class_object_type.derivation_count = 0;
      class_object_type.derivation_index = 0;
      allocate_derivation_table((unsigned int *)&class_object_type.derivation_table, 1);
      set_derivation_at(&class_object_type, 0, 0, (int)struct_record);
      if ( cxx_type_needs_destruction(&class_object_type) )
      {
        saved_lookup_pending = cxx_lookup_pending;
        cxx_lookup_pending = 1;
        saved_identifier_text = backend_save_operand_text(&identifier_text);
        lib_strcpy(&identifier_text, struct_record->name);
        parameter_scope = begin_parameter_scope(struct_record);
        cxx_scope_qualifier = 0;
        implicit_destructor_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
        implicit_destructor_type.derivation_count = 1;
        implicit_destructor_type.derivation_index = 0;
        allocate_derivation_table(&implicit_destructor_type.derivation_table, 1);
        set_derivation_at(&implicit_destructor_type, 0, 2, parameter_scope);
        cxx_declare_member_function(0, 0, &implicit_destructor_type, 2, 0, 0);
        ccm_restore_diagnostic_text(&identifier_text, saved_identifier_text);
        cxx_lookup_pending = saved_lookup_pending;
      }
    }
    if ( cxx_base_classes || base_list )
      cxx_complete_virtual_class_layout(struct_record);
    cxx_check_class_initialization(struct_record, 1);
    cxx_current_class = saved_class_record;
    CCM1Q_LOW_U16(cxx_class_depth) = cxx_class_depth - 1;
    cxx_class_flags = saved_class_flags;
    cxx_base_classes = saved_base_classes;
    cxx_base_flags = saved_base_flags;
    cxx_class_pending_names = cxx_pending_names;
    cxx_pending_names = saved_pending_names;
    result = (short)cxx_class_depth;
    if ( !(unsigned short)cxx_class_depth )
      cxx_pending_names_count = 0;
  }
  if ( !allocation_size )
  {
    if ( compiler_options.dialect )
    {
      result = backend_type_size_bytes(&signed_char_type_header);
      allocation_size = result;
    }
    else
    {
      aggregate_text = aggregate_kind_text(allocation_mode);
      return report_error_with_text(str_invalid_empty, (int)aggregate_text);
    }
  }
  return result;
}
