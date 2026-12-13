#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int identifier_pending;
extern int cxx_declaration_seen;
extern int next_token();
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_not_followed_by_identifier[];
extern int unget_token();
extern char *copy_token_name();
extern int __cdecl find_typedef_symbol(int);
extern int cxx_access_symbol;
extern int __cdecl listing_note_label(char *Buffer, int);
extern char identifier_text;
extern char listing_open;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl make_tagged_type(int, int);
extern void *__cdecl cxx_record_pending_name(SdsNameListBlock **);
extern int cxx_pending_names;
extern int cxx_pending_names_count;
extern int cxx_explicit_scope;
extern int cxx_access_scope_kind;
extern int __cdecl cxx_copy_lookup_state(void *, const void *);
extern int name_lookup_cache[];
extern int cxx_access_scope_names[17];
extern int cxx_class_depth[];
extern char str_invalid_type_combination[];
extern int char_kind_code;
extern int cxx_access_scope_found;
extern int specifiers_declared_tag;
extern SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *type_header, char, int);
extern char str_storage_class_not_combinable_wit[];
extern int cxx_linkage_specification(void);
extern char str_unrecognized_linkage_type_specif[];
extern char str_linkage_specifier_not_valid_in_t[];
extern int peek_token();
extern int cxx_class_flags;
extern int internal_symbol_tail;
extern int __cdecl find_declared_symbol(int, int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_use_of_type[];
extern char str_tag_already_defined[];
extern char str_type_already_defined[];
extern int __cdecl cxx_tag_conflicts_with_typedef(void);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int member_access_current;
extern SdsSymbol *__cdecl cxx_new_nested_tag(char);
extern int *__cdecl new_scoped_symbol(int *, char *Source, char);
extern int nominal_record_unflagged();
extern int last_declared_tag;
extern char tag_mark_name_a[4];
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char);
extern SdsSymbol *cxx_current_class;
extern int __cdecl ccm_find_internal_symbol(char);
extern char str_invalid_use_of_type_3[];
extern char str_redefinition_of_tag[];
extern int __cdecl expect_token(int);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int allocation_size;
extern int registers_taken;
extern short push_new_scope();
extern unsigned int __cdecl parse_enum_body(int);
extern int __cdecl parse_member_declarations(int allocation_mode, SdsSymbol *, int, int, int);
extern void advance_scope_stack();
extern char tag_mark_name_b[4];
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern char str_illegal_use_of_inline[];
extern char str_template_preceded_by_illegal_s[];
extern int cxx_skip_unsupported_template(void);
int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *storage_class_out, unsigned char *inline_out, unsigned char *linkage_out);

int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *storage_class_out, unsigned char *inline_out, unsigned char *linkage_out)
{
  int new_tag_created;
  int base_keyword;
  int scope_prefixed;
  int class_keyword;
  int qualifier_derived_mask;
  int typedef_found;
  int signedness_keyword;
  int aggregate_keyword;
  int symbol_tail_before;
  int volatile_keyword;
  int struct_alignment;
  unsigned short saved_class_lookup[34];
  int token_value;
  int defines_type;
  SdsSymbol *cursor;
  SdsSymbol *outer_tag;
  SdsSymbol *tag_record;
  int saved_allocation_size;
  int saved_registers_taken;
  enum SdsSymbolKind tag_end_kind;
  int const_keyword;
  int tag_symbol;
  int qualifier_bits;
  int size_keyword;
  enum SdsSymbolKind tag_kind;

  *storage_class_out = 0;
  *inline_out = 0;
  if ( linkage_out )
    *linkage_out = 1;
  base_keyword = TOKEN_NONE;
  size_keyword = TOKEN_NONE;
  volatile_keyword = TOKEN_NONE;
  const_keyword = TOKEN_NONE;
  signedness_keyword = TOKEN_NONE;
  defines_type = 0;
  class_keyword = 0;
  scope_prefixed = 0;
  typedef_found = 0;
  new_tag_created = 0;
  identifier_pending = 0;
  if ( cxx_declaration_seen )
    goto resolve_typedef_name;
  while ( 2 )
  {
    token_value = next_token();
    switch ( token_value )
    {
      case TOKEN_SCOPE:
        if ( next_token() != TOKEN_IDENTIFIER )
        {
          ccm_raw_template_message(str_not_followed_by_identifier);
          unget_token();
          goto complete_declared_type;
        }
        scope_prefixed = 1;
finish_builtin_type:
        if ( !base_keyword && (signedness_keyword || size_keyword) )
          base_keyword = TOKEN_KEYWORD_INT;
        if ( base_keyword )
        {
end_specifier_scan:
          unget_token();
          goto complete_declared_type;
        }
        copy_token_name();
resolve_typedef_name:
        cxx_declaration_seen = 0;
        tag_symbol = find_typedef_symbol(scope_prefixed);
        if ( tag_symbol )
        {
          typedef_found = 1;
          cxx_access_symbol = tag_symbol;
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
          base_keyword = TOKEN_KEYWORD_STRUCT;
          tag_record = (SdsSymbol *)tag_symbol;
          if ( *(unsigned char *)(tag_symbol + 20) == 99 )
            copy_words8(type_header, &tag_record->type_header.kind_qualifiers);
          else
            make_tagged_type((int)type_header, tag_symbol);
          if ( cxx_pending_names_count )
            cxx_record_pending_name((SdsNameListBlock **)&cxx_pending_names);
          continue;
        }
        identifier_pending = 1;
        if ( compiler_options.dialect )
        {
          cxx_explicit_scope = cxx_access_scope_kind;
          if ( cxx_access_scope_kind )
            cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_access_scope_names));
          else
            cxx_copy_lookup_state((void *)(name_lookup_cache), (const void *)(cxx_class_depth));
        }
complete_declared_type:
        if ( base_keyword != TOKEN_KEYWORD_STRUCT )
        {
          type_header->kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
          type_header->derivation_count = 0;
        }
        qualifier_derived_mask = 0;
        qualifier_bits = 0;
        if ( volatile_keyword == TOKEN_KEYWORD_VOLATILE )
        {
          qualifier_bits |= CCM1Q_TYPE_VOLATILE;
          qualifier_derived_mask = 2;
        }
        if ( const_keyword == TOKEN_KEYWORD_CONST )
        {
          qualifier_bits |= CCM1Q_TYPE_CONST;
          qualifier_derived_mask |= 1u;
        }
        if ( signedness_keyword == TOKEN_KEYWORD_UNSIGNED )
          qualifier_bits |= CCM1Q_TYPE_UNSIGNED;
        switch ( base_keyword )
        {
          case TOKEN_NONE:
            if ( size_keyword || qualifier_bits || signedness_keyword )
            {
              if ( !signedness_keyword )
                qualifier_bits |= CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
              if ( size_keyword )
              {
                if ( size_keyword == TOKEN_KEYWORD_LONG )
                {
                  type_header->kind_qualifiers = qualifier_bits | CCM1Q_TYPE_KIND_LONG;
                }
                else if ( size_keyword == TOKEN_KEYWORD_SHORT )
                {
                  type_header->kind_qualifiers = qualifier_bits | CCM1Q_TYPE_KIND_SHORT;
                }
              }
              else
              {
                type_header->kind_qualifiers = qualifier_bits | CCM1Q_TYPE_KIND_INT;
              }
            }
            goto apply_plain_char_signedness;
          case TOKEN_KEYWORD_CHAR:
            if ( size_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            if ( !signedness_keyword )
              qualifier_bits |= CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
            type_header->kind_qualifiers = qualifier_bits | CCM1Q_TYPE_KIND_CHAR;
            goto apply_plain_char_signedness;
          case TOKEN_KEYWORD_DOUBLE:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~CCM1Q_TYPE_UNSIGNED;
            }
            if ( !size_keyword )
              goto set_double_kind;
            if ( size_keyword == TOKEN_KEYWORD_LONG )
            {
              type_header->kind_qualifiers = CCM1Q_TYPE_KIND_LONG_DOUBLE;
            }
            else
            {
              ccm_raw_template_message(str_invalid_type_combination);
set_double_kind:
              type_header->kind_qualifiers = CCM1Q_TYPE_KIND_DOUBLE;
            }
            type_header->kind_qualifiers |= qualifier_bits;
apply_plain_char_signedness:
            if ( base_keyword != TOKEN_KEYWORD_STRUCT && !signedness_keyword && !type_header->derivation_count && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_CHAR )
              type_header->kind_qualifiers |= char_kind_code;
            cxx_access_scope_found = typedef_found;
            specifiers_declared_tag = new_tag_created;
            return defines_type;
          case TOKEN_KEYWORD_FLOAT:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~CCM1Q_TYPE_UNSIGNED;
            }
            if ( size_keyword )
            {
              if ( size_keyword == TOKEN_KEYWORD_LONG )
              {
                type_header->kind_qualifiers = CCM1Q_TYPE_KIND_DOUBLE;
              }
              else if ( size_keyword == TOKEN_KEYWORD_SHORT )
              {
                type_header->kind_qualifiers = CCM1Q_TYPE_KIND_FLOAT;
                ccm_raw_template_message(str_invalid_type_combination);
              }
            }
            else
            {
              type_header->kind_qualifiers = CCM1Q_TYPE_KIND_FLOAT;
            }
            type_header->kind_qualifiers |= qualifier_bits;
            goto apply_plain_char_signedness;
          case TOKEN_KEYWORD_INT:
            if ( !signedness_keyword )
              qualifier_bits |= CCM1Q_TYPE_IMPLICIT_SIGNEDNESS;
            if ( size_keyword )
            {
              if ( size_keyword == TOKEN_KEYWORD_LONG )
              {
                type_header->kind_qualifiers = CCM1Q_TYPE_KIND_LONG;
              }
              else if ( size_keyword == TOKEN_KEYWORD_SHORT )
              {
                type_header->kind_qualifiers = CCM1Q_TYPE_KIND_SHORT;
              }
            }
            else
            {
              type_header->kind_qualifiers = CCM1Q_TYPE_KIND_INT;
            }
            type_header->kind_qualifiers |= qualifier_bits;
            goto apply_plain_char_signedness;
          case TOKEN_KEYWORD_STRUCT:
            if ( signedness_keyword )
            {
              ccm_raw_template_message(str_invalid_type_combination);
              qualifier_bits &= ~CCM1Q_TYPE_UNSIGNED;
            }
            if ( size_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            if ( qualifier_bits )
              add_type_qualifier(type_header, qualifier_bits, qualifier_derived_mask);
            goto apply_plain_char_signedness;
          case TOKEN_KEYWORD_VOID:
            if ( size_keyword || signedness_keyword )
              ccm_raw_template_message(str_invalid_type_combination);
            type_header->kind_qualifiers = qualifier_bits | CCM1Q_TYPE_KIND_VOID;
            goto apply_plain_char_signedness;
          default:
            goto apply_plain_char_signedness;
        }
      case TOKEN_IDENTIFIER:
        goto finish_builtin_type;
      case TOKEN_KEYWORD_AUTO:
      case TOKEN_KEYWORD_REGISTER:
        if ( *inline_out )
          ccm_raw_template_message(str_storage_class_not_combinable_wit);
        goto set_storage_class;
      case TOKEN_KEYWORD_CHAR:
      case TOKEN_KEYWORD_DOUBLE:
      case TOKEN_KEYWORD_FLOAT:
      case TOKEN_KEYWORD_INT:
      case TOKEN_KEYWORD_VOID:
        if ( base_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        base_keyword = token_value;
        continue;
      case TOKEN_KEYWORD_CONST:
        if ( const_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        const_keyword = token_value;
        continue;
      case TOKEN_KEYWORD_ENUM:
        tag_kind = SDS_SYMBOL_ENUM_TAG;
        tag_end_kind = SDS_SYMBOL_ENUM_END;
        goto start_tagged_type;
      case TOKEN_KEYWORD_EXTERN:
        if ( compiler_options.dialect && peek_token() == TOKEN_STRING_LITERAL )
        {
          next_token();
          if ( linkage_out )
          {
            *linkage_out = cxx_linkage_specification();
            if ( *linkage_out == 1 )
              ccm_raw_template_message(str_unrecognized_linkage_type_specif);
          }
          else
          {
            ccm_raw_template_message(str_linkage_specifier_not_valid_in_t);
          }
        }
        goto set_storage_class;
      case TOKEN_KEYWORD_LONG:
      case TOKEN_KEYWORD_SHORT:
        if ( size_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        size_keyword = token_value;
        continue;
      case TOKEN_KEYWORD_SIGNED:
      case TOKEN_KEYWORD_UNSIGNED:
        if ( signedness_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        signedness_keyword = token_value;
        continue;
      case TOKEN_KEYWORD_STATIC:
      case TOKEN_KEYWORD_FRIEND:
      case TOKEN_KEYWORD_VIRTUAL:
set_storage_class:
        if ( *storage_class_out )
          ccm_raw_template_message(str_invalid_type_combination);
        *storage_class_out = token_value;
        continue;
      case TOKEN_KEYWORD_STRUCT:
        goto set_class_record_kinds;
      case TOKEN_KEYWORD_TYPEDEF:
        cxx_class_flags = internal_symbol_tail;
        if ( *storage_class_out && (*storage_class_out != 77 || !linkage_out || *linkage_out == 1) )
          ccm_raw_template_message(str_invalid_type_combination);
        *storage_class_out = token_value;
        continue;
      case TOKEN_KEYWORD_UNION:
        tag_kind = SDS_SYMBOL_UNION_TAG;
        tag_end_kind = SDS_SYMBOL_UNION_END;
        goto start_tagged_type;
      case TOKEN_KEYWORD_VOLATILE:
        if ( volatile_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        volatile_keyword = token_value;
        continue;
      case TOKEN_KEYWORD_CLASS:
        class_keyword = 1;
        token_value = TOKEN_KEYWORD_STRUCT;
set_class_record_kinds:
        tag_kind = SDS_SYMBOL_STRUCT_TAG;
        tag_end_kind = SDS_SYMBOL_STRUCT_END;
start_tagged_type:
        if ( base_keyword )
          ccm_raw_template_message(str_invalid_type_combination);
        base_keyword = TOKEN_KEYWORD_STRUCT;
        aggregate_keyword = token_value;
        outer_tag = 0;
        token_value = next_token();
        if ( token_value == TOKEN_IDENTIFIER )
        {
          copy_token_name();
          token_value = next_token();
          if ( token_value != TOKEN_LEFT_BRACE && (!compiler_options.dialect || tag_kind == SDS_SYMBOL_ENUM_TAG || token_value != TOKEN_COLON) )
          {
            unget_token();
            tag_symbol = find_declared_symbol(token_value, (char)*storage_class_out);
            if ( tag_symbol )
            {
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              tag_record = (SdsSymbol *)tag_symbol;
              if ( *(char *)(tag_symbol + 20) == tag_kind )
              {
                if ( compiler_options.dialect && (tag_record->flags & 0x4000) != 0 )
                  report_error_with_text(str_invalid_use_of_type, (int)&identifier_text);
              }
              else
              {
                report_error_with_text(str_tag_already_defined, (int)&identifier_text);
              }
            }
            else
            {
              if ( listing_open )
                listing_note_label(&identifier_text, 0);
              if ( compiler_options.dialect && cxx_tag_conflicts_with_typedef() )
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
              if ( nominal_record_unflagged() && token_value == TOKEN_SEMICOLON )
              {
                tag_record = (SdsSymbol *)*ccm_create_internal_symbol(&tag_symbol, &identifier_text, tag_kind, 0);
                if ( member_access_current )
                  tag_record->flags |= member_access_current;
              }
              else if ( compiler_options.dialect )
              {
                tag_symbol = (int)cxx_new_nested_tag(tag_kind);
                tag_record = (SdsSymbol *)tag_symbol;
              }
              else
              {
                tag_record = (SdsSymbol *)*new_scoped_symbol(&tag_symbol, &identifier_text, tag_kind);
              }
              tag_record->payload = 0;
              new_tag_created = 1;
              last_declared_tag = tag_symbol;
              *(unsigned int *)(*ccm_create_internal_symbol((int *)&cursor, tag_mark_name_a, tag_end_kind, 0) + 4) = 0;
            }
            make_tagged_type((int)type_header, tag_symbol);
            continue;
          }
          if ( nominal_record_unflagged() )
            tag_symbol = (int)cxx_find_nested_tag(cxx_current_class, 1);
          else
            tag_symbol = ccm_find_internal_symbol(5);
          if ( tag_symbol )
          {
            tag_record = (SdsSymbol *)tag_symbol;
            if ( *(char *)(tag_symbol + 8) >= 0 )
            {
              if ( compiler_options.dialect && (tag_record->flags & 0x4000) != 0 )
                report_error_with_text(str_invalid_use_of_type_3, (int)&identifier_text);
              else
                outer_tag = (SdsSymbol *)tag_symbol;
            }
            else
            {
              report_error_with_text(str_redefinition_of_tag, (int)&identifier_text);
            }
          }
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
        }
        else
        {
          identifier_text = 0;
          if ( !compiler_options.dialect || token_value != TOKEN_COLON )
          {
            unget_token();
            token_value = TOKEN_LEFT_BRACE;
            expect_token(TOKEN_LEFT_BRACE);
          }
        }
        if ( compiler_options.dialect && identifier_text && !tag_symbol && !outer_tag && cxx_tag_conflicts_with_typedef() )
          report_error_with_text(str_type_already_defined, (int)&identifier_text);
        symbol_tail_before = internal_symbol_tail;
        if ( nominal_record_unflagged() )
        {
          tag_record = (SdsSymbol *)*ccm_create_internal_symbol(&tag_symbol, &identifier_text, tag_kind, 0);
          if ( member_access_current )
            tag_record->flags |= member_access_current;
        }
        else
        {
          tag_record = (SdsSymbol *)*new_scoped_symbol(&tag_symbol, &identifier_text, tag_kind);
        }
        tag_record->payload = 0;
        tag_record->flags |= 0x80u;
        if ( compiler_options.member_pointer_model != MEMBER_POINTER_INFER_FROM_CLASS )
        {
          if ( compiler_options.member_pointer_model == MEMBER_POINTER_MULTIPLE_INHERITANCE )
          {
            tag_record->flags |= 0x2000000u;
          }
          else if ( compiler_options.member_pointer_model == MEMBER_POINTER_VIRTUAL_INHERITANCE )
          {
            tag_record->flags |= 0x4000000u;
          }
        }
        make_tagged_type((int)type_header, tag_symbol);
        if ( outer_tag )
        {
          tag_record = outer_tag;
          copy_words8(&outer_tag->type_header.kind_qualifiers, type_header);
          tag_record->flags |= 8u;
          *(unsigned int *)(tag_symbol + 8) |= tag_record->flags & 0x6000000;
          next_member_record(&cursor, &outer_tag);
          if ( cursor )
            cursor->flags |= 8u;
        }
        saved_allocation_size = allocation_size;
        saved_registers_taken = registers_taken;
        allocation_size = 0;
        push_new_scope();
        if ( aggregate_keyword == TOKEN_KEYWORD_ENUM )
        {
          parse_enum_body(tag_symbol);
        }
        else
        {
          saved_class_lookup[0] = 0;
          if ( !nominal_record_unflagged() && cxx_current_class )
          {
            cxx_copy_lookup_state((void *)(saved_class_lookup), (const void *)(cxx_class_depth));
            CCM1Q_LOW_U16(cxx_class_depth[0]) = 0;
          }
          parse_member_declarations(6 - (aggregate_keyword == TOKEN_KEYWORD_STRUCT), (SdsSymbol *)tag_symbol, symbol_tail_before, class_keyword, token_value == TOKEN_COLON);
          if ( saved_class_lookup[0] )
            cxx_copy_lookup_state((void *)(cxx_class_depth), (const void *)(saved_class_lookup));
        }
        advance_scope_stack();
        defines_type = 1;
        *(unsigned int *)(*ccm_create_internal_symbol((int *)&cursor, tag_mark_name_b, tag_end_kind, 0) + 4) = 0;
        if ( compiler_options.dialect && cxx_current_class )
          make_tagged_type((int)&cursor->type_header, (int)cxx_current_class);
        if ( aggregate_keyword != TOKEN_KEYWORD_ENUM )
        {
          tag_record = (SdsSymbol *)tag_symbol;
          *(unsigned int *)(tag_symbol + 4) = allocation_size;
          struct_alignment = type_alignment(type_header);
          if ( struct_alignment )
          {
            while ( allocation_size % struct_alignment )
              ++allocation_size;
          }
          if ( compiler_options.word_align_aggregates && (allocation_size & 1) != 0 )
            ++allocation_size;
        }
        tag_record = (SdsSymbol *)tag_symbol;
        *(unsigned int *)(tag_symbol + 4) = allocation_size;
        allocation_size = saved_allocation_size;
        registers_taken = saved_registers_taken;
        expect_token(TOKEN_RIGHT_BRACE);
        continue;
      case TOKEN_KEYWORD_INLINE:
        if ( *storage_class_out && *storage_class_out != 89 && *storage_class_out != 126 && *storage_class_out != 115 )
          ccm_raw_template_message(str_illegal_use_of_inline);
        *inline_out = token_value;
        continue;
      case TOKEN_KEYWORD_TEMPLATE:
        if ( *storage_class_out || *inline_out || base_keyword || size_keyword || signedness_keyword || const_keyword || volatile_keyword )
          ccm_raw_template_message(str_template_preceded_by_illegal_s);
        *storage_class_out = token_value;
        volatile_keyword = TOKEN_NONE;
        const_keyword = TOKEN_NONE;
        signedness_keyword = TOKEN_NONE;
        size_keyword = TOKEN_NONE;
        base_keyword = TOKEN_NONE;
        cxx_skip_unsupported_template();
        continue;
      default:
        goto end_specifier_scan;
    }
  }
}
