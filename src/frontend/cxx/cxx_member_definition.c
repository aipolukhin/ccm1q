/* Resolves an out-of-class member definition, adjusts special-member declarations and checks the declaration against the class member. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsClassLookupState name_lookup_cache;
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_constructor_destructor_cannot_ha[];
extern char identifier_text[256];
extern void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int, int);
extern int __cdecl set_derivation(int, int, int, int);
extern int __cdecl set_derivation_at(int, int, int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int cxx_lookup_pending;
extern char str_constructor_destructor_must_be_f[];
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_illegal_use_of_complement_operat[];
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *lookup_class, SdsTypeHeader *requested_type);
extern char __cdecl cxx_append_identifier_component(char *name_component);
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);
extern char str_conversion_function_cannot_have_a[];
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern char str_operator_applies_only_to_funct[];
extern char str_conversion_function_cannot_have_r[];
extern int cxx_scope_qualifier;
extern int cxx_operator_symbol;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern char ccm1q_ref_text_this_1[];
extern SdsSymbol *__cdecl cxx_find_unmarked_nonpure_virtual(SdsSymbol *class_record);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_deferred_definitions;
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern int __cdecl base_type_is_array(SdsTypeHeader *);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_type_mismatch_on[];
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern char str_not_static_or_function_memb[];
extern char str_invalid_storage_class_for_member_2[];
extern char str_static_members_can_be_defined_on[];
extern char str_undefined_member[];
SdsSymbol *__cdecl cxx_member_definition(int scope_kind, int explicit_storage_class, int explicit_type_seen, SdsTypeHeader *function_type, unsigned char *defining_inline);

SdsSymbol *__cdecl cxx_member_definition(int scope_kind, int explicit_storage_class, int explicit_type_seen, SdsTypeHeader *function_type, unsigned char *defining_inline)
{
  SdsTypeHeader type_header;
  int byte_count;
  int marked_count;
  SdsTypeHeader prepared_type;
  SdsSymbol *formal_record;
  SdsSymbol *lookup_class;
  SdsSymbol *start;
  SdsSymbol *matching_member_function;
  SdsSymbol *cursor;

  lookup_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
  if ( !lib_strcmp(lookup_class->name, identifier_text) )
  {
    if ( header_is_function(function_type) )
    {
      if ( explicit_type_seen )
      {
        ccm_raw_template_message(str_constructor_destructor_cannot_ha);
      }
      else if ( cxx_lookup_pending )
      {
        function_type->kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
      else
      {
        copy_type_derivations(function_type, (int)&prepared_type, 2);
        if ( lookup_class->record_class == SDS_SYMBOL_STRUCT_TAG )
          prepared_type.kind_qualifiers = CCM1Q_TYPE_KIND_STRUCT;
        else
          prepared_type.kind_qualifiers = CCM1Q_TYPE_KIND_UNION;
        prepared_type.derivation_count = 2;
        set_derivation((int)&prepared_type, 1, 4, 0);
        set_derivation_at((int)&prepared_type, 2, 0, (int)lookup_class);
        copy_words8(function_type, &prepared_type);
        identifier_text[0] = 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_constructor_destructor_must_be_f);
    }
  }
  else if ( cxx_lookup_pending )
  {
    ccm_raw_template_message(str_illegal_use_of_complement_operat);
  }
  matching_member_function = cxx_find_matching_member_function(lookup_class, function_type);
  if ( !identifier_text[0] || identifier_text[0] == '~' )
    cxx_append_identifier_component(lookup_class->name);
  cxx_prefix_scope_to_identifier(&name_lookup_cache);
  if ( matching_member_function )
  {
    if ( cxx_scope_qualifier && !cxx_operator_symbol )
    {
      if ( header_is_function(function_type) )
      {
        if ( cxx_count_function_parameters(&marked_count, function_type, 8u) )
          ccm_raw_template_message(str_conversion_function_cannot_have_a);
      }
      else
      {
        ccm_raw_template_message(str_operator_applies_only_to_funct);
      }
      if ( explicit_type_seen )
        ccm_raw_template_message(str_conversion_function_cannot_have_r);
      copy_words8(function_type, &matching_member_function->type_header.kind_qualifiers);
    }
    if ( header_is_function(function_type) )
    {
      if ( (matching_member_function->flags & 0x2000000) != 0 )
      {
        start = (SdsSymbol *)ccm_function_descriptor(function_type);
        formal_record = *next_parameter_record(&cursor, &start);
        if ( formal_record->record_class != SDS_SYMBOL_FORMAL_END && !lib_strcmp(formal_record->name, ccm1q_ref_text_this_1) )
        {
          byte_count = 0;
          copy_words8(&prepared_type, &formal_record->type_header.kind_qualifiers);
          allocate_member_offset(&byte_count, &prepared_type, 3, 0);
          cursor = formal_record->next;
          formal_record = start;
          start->next = cursor;
          if ( (formal_record->formal_parameter_flags & 2) != 0 )
          {
            byte_count = ((formal_record->payload & 0x1FFFCu) >> 2) - byte_count;
            if ( byte_count )
            {
              formal_record->payload = (4 * byte_count) & 0x1FFFC | formal_record->payload & 0xFFFE0003;
            }
            else
            {
              formal_record->payload &= ~2u;
              formal_record->payload &= 0xFFFE0003;
            }
          }
        }
      }
      else
      {
        cursor = cxx_find_unmarked_nonpure_virtual(lookup_class);
        if ( cursor && cursor == matching_member_function )
        {
          if ( *defining_inline )
          {
            matching_member_function->flags |= 0x4000u;
            cursor = cxx_find_unmarked_nonpure_virtual(lookup_class);
            if ( !cursor )
              append_symbol_to_block_list(lookup_class, &cxx_deferred_definitions);
          }
          else
          {
            append_symbol_to_block_list(lookup_class, &cxx_deferred_definitions);
          }
        }
      }
    }
    else if ( (matching_member_function->flags & 0x2000000) != 0 )
    {
      if ( types_assignable(function_type, &matching_member_function->type_header.kind_qualifiers, 1) )
      {
        if ( base_type_is_array(function_type) )
        {
          if ( base_type_is_array(&matching_member_function->type_header) )
          {
            if ( !ccm_header_mode_word(function_type) )
            {
              byte_count = ccm_header_mode_word(&matching_member_function->type_header);
              if ( byte_count )
              {
                copy_type_derivations(function_type, (int)&type_header, 0);
                marked_count = ccm_derivation_kind(&type_header);
                set_derivation((int)&type_header, 0, marked_count, byte_count);
                copy_words8(function_type, &type_header);
              }
            }
          }
        }
      }
      else
      {
        report_error_with_text(str_type_mismatch_on, (int)identifier_text);
      }
    }
    else
    {
      report_error_with_text(str_not_static_or_function_memb, (int)identifier_text);
    }
    if ( explicit_storage_class )
      ccm_raw_template_message(str_invalid_storage_class_for_member_2);
    if ( scope_kind != 1 )
      ccm_raw_template_message(str_static_members_can_be_defined_on);
  }
  else
  {
    report_error_with_text(str_undefined_member, (int)identifier_text);
  }
  return matching_member_function;
}
