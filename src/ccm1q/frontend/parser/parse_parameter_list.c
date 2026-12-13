#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern char in_parameter_list;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int stack_top_mode();
extern char str_this[];
extern int __cdecl make_tagged_type(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char str_dtor[];
extern char str_ctor[];
extern int cxx_lookup_pending;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char identifier_text;
extern unsigned int __cdecl cxx_has_virtual_base(SdsSymbol *record);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_type_definition_not_allowed_in_t[];
extern int __cdecl parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *, unsigned char *, unsigned char *);
extern int next_token();
extern int __cdecl parse_parameter_type(unsigned int *, int, int);
extern int peek_token();
extern int __cdecl adjust_parameter_type(SdsTypeHeader *type_header);
extern char str_invalid_class_for_parameter[];
extern int __cdecl class_register_free(SdsTypeHeader *type_header);
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_identifier_redefined[];
extern char str_identifier_cannot_have_q[];
extern int cxx_explicit_scope;
extern int __cdecl listing_note_label(char *Buffer, int);
extern char listing_open;
extern int default_argument_count;
extern void __cdecl cxx_defer_default_argument(void);
extern int __cdecl cxx_parse_default_argument(SdsSymbol *, int);
extern int nominal_record_unflagged();
extern int unget_token();
extern char str_missing_type_on_prototype_parame[];
extern int __cdecl header_is_void(unsigned char *);
extern int identifier_pending;
extern char *copy_token_name();
extern char str_missing_parameter_after_comma[];
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern unsigned int __cdecl parameter_bytes(SdsFunctionDescriptor *);
SdsFunctionDescriptor *__cdecl parse_parameter_list(char *diagnostic_context, SdsSymbol *member_class);

SdsFunctionDescriptor *__cdecl parse_parameter_list(char *diagnostic_context, SdsSymbol *member_class)
{
  int argument_count;
  int parameter_symbol;
  SdsTypeHeader specifier_type;
  int separator;
  char storage_class[4];
  unsigned char inline_flag[4];
  int parameter_position;
  char saved_in_parameter_list;
  int variadic;
  int scratch_symbol;
  SdsTypeHeader parameter_type;
  SdsFunctionDescriptor *descriptor;
  int end_symbol;

  saved_in_parameter_list = in_parameter_list;
  in_parameter_list = 1;
  variadic = 0;
  parameter_position = 1;
  ccm_create_internal_symbol((int *)&descriptor, 0, SDS_SYMBOL_FORMAL_LIST, 0);
  if ( stack_top_mode() )
    descriptor->flags_and_parameter_count = 2;
  else
    descriptor->flags_and_parameter_count = 0;
  if ( member_class )
  {
    ccm_create_internal_symbol(&scratch_symbol, str_this, SDS_SYMBOL_FRAME_OBJECT, 0);
    *(unsigned int *)(scratch_symbol + 8) |= 0x200u;
    make_tagged_type((int)&parameter_type, (int)member_class);
    parameter_type.derivation_count = 1;
    parameter_type.derivation_index = -5;
    copy_words8((unsigned int *)(scratch_symbol + 24), &parameter_type);
    if ( !lib_strcmp(&identifier_text, member_class->name) && (cxx_lookup_pending || cxx_has_virtual_base(member_class)) )
    {
      ccm_create_internal_symbol(&scratch_symbol, &str_dtor[(str_ctor - str_dtor) & ((cxx_lookup_pending != 0) - 1)], SDS_SYMBOL_FRAME_OBJECT, 0);
      *(unsigned int *)(scratch_symbol + 8) |= 0x200u;
      parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      parameter_type.derivation_count = 0;
      copy_words8((unsigned int *)(scratch_symbol + 24), &parameter_type);
    }
  }
  if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, 0) && compiler_options.dialect )
    ccm_raw_template_message(str_type_definition_not_allowed_in_t);
  if ( inline_flag[0] && !storage_class[0] )
    storage_class[0] = 89;
  if ( specifier_type.kind_qualifiers || storage_class[0] || compiler_options.dialect && peek_token() == TOKEN_ELLIPSIS )
  {
    descriptor->flags_and_parameter_count |= 1u;
    if ( compiler_options.dialect && !specifier_type.kind_qualifiers && peek_token() == TOKEN_ELLIPSIS )
    {
      next_token();
      parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
      parameter_type.derivation_count = 0;
      variadic = 1;
    }
    else
    {
      if ( !specifier_type.kind_qualifiers )
      {
        specifier_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
        specifier_type.derivation_count = 0;
      }
      parse_parameter_type(&specifier_type, (int)&parameter_type, 0);
    }
    if ( !header_is_void(&parameter_type) )
    {
      while ( 1 )
      {
        adjust_parameter_type(&parameter_type);
        if ( storage_class[0] && storage_class[0] != 84 && (!compiler_options.dialect || storage_class[0] != 66) )
          ccm_raw_template_message(str_invalid_class_for_parameter);
        if ( storage_class[0] == 84 && class_register_free(&parameter_type) == -1 )
          storage_class[0] = 0;
        if ( identifier_text )
        {
          scratch_symbol = ccm_find_internal_symbol(4);
          if ( scratch_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( compiler_options.dialect && cxx_explicit_scope )
            report_error_with_text(str_identifier_cannot_have_q, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
        }
        ccm_create_internal_symbol(&parameter_symbol, &identifier_text, SDS_SYMBOL_FRAME_OBJECT, 1);
        *(unsigned int *)(parameter_symbol + 8) |= (storage_class[0] == 84 ? 0x800 : 0) | 0x200;
        copy_words8((unsigned int *)(parameter_symbol + 24), &parameter_type);
        if ( compiler_options.dialect && peek_token() == TOKEN_ASSIGN )
        {
          *(unsigned int *)(parameter_symbol + 8) |= 0x4000u;
          *(unsigned short *)(parameter_symbol + 18) = default_argument_count++;
          next_token();
          if ( nominal_record_unflagged() )
            cxx_defer_default_argument();
          else
            cxx_parse_default_argument((SdsSymbol *)parameter_symbol, parameter_position);
        }
        ++parameter_position;
        separator = next_token();
        if ( separator != TOKEN_COMMA )
        {
          unget_token();
          if ( !compiler_options.dialect || separator != TOKEN_ELLIPSIS )
            break;
        }
        if ( next_token() == TOKEN_ELLIPSIS )
        {
          variadic = 1;
          break;
        }
        unget_token();
        if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, 0) && compiler_options.dialect )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( inline_flag[0] && !storage_class[0] )
          storage_class[0] = 89;
        if ( !specifier_type.kind_qualifiers && !storage_class[0] )
        {
          ccm_raw_template_message(str_missing_type_on_prototype_parame);
          break;
        }
        if ( !specifier_type.kind_qualifiers )
        {
          specifier_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
          specifier_type.derivation_count = 0;
        }
        parse_parameter_type(&specifier_type, (int)&parameter_type, 0);
      }
    }
  }
  else
  {
    separator = 1;
    if ( !identifier_pending )
      goto read_parameter_name;
    identifier_pending = 0;
    while ( 1 )
    {
      scratch_symbol = ccm_find_internal_symbol(4);
      if ( scratch_symbol )
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
      if ( listing_open )
        listing_note_label(&identifier_text, 0);
      ccm_create_internal_symbol(&scratch_symbol, &identifier_text, SDS_SYMBOL_FRAME_OBJECT, 1);
      *(unsigned int *)(scratch_symbol + 8) |= 0x200u;
      if ( next_token() != TOKEN_COMMA )
        break;
      separator = 0;
read_parameter_name:
      if ( next_token() != TOKEN_IDENTIFIER )
        goto check_parameter_separator;
      copy_token_name();
    }
    separator = 1;
check_parameter_separator:
    unget_token();
    if ( !separator )
      ccm_raw_template_message(str_missing_parameter_after_comma);
  }
  ccm_create_internal_symbol(&end_symbol, 0, SDS_SYMBOL_FORMAL_END, 0);
  if ( variadic )
  {
    *(unsigned int *)(end_symbol + 4) |= 1u;
    ccm_set_descriptor_count(descriptor, 0, diagnostic_context, 1);
  }
  if ( (descriptor->flags_and_parameter_count & 3) == 3 )
  {
    argument_count = parameter_bytes(descriptor);
    ccm_set_descriptor_count(descriptor, argument_count, diagnostic_context, 1);
  }
  in_parameter_list = saved_in_parameter_list;
  return descriptor;
}
