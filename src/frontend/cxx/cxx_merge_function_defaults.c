/* Checks overload redeclarations and merges default arguments from an earlier declaration, updating inline parameter references when needed. */
/* While searching earlier declarations, a nonzero +0x15 byte on a parameter rejects that
 * candidate. The same offset is declared linkage in symbol records. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "symbol_kinds.h"
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_operator_function_cannot_have_de[];
extern int cxx_scope_qualifier;
extern char *__cdecl backend_save_operand_text(char *Source);
extern char identifier_text[256];
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *__cdecl cxx_find_matching_member_function(SdsSymbol *cursor, SdsTypeHeader *type_header);
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source);
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
extern int __cdecl cxx_compare_function_types(SdsTypeHeader *, SdsTypeHeader *, int, int);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_function_already_declared_w[];
extern char current_storage_class;
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern void *rt_memmove(void *, const void *, size_t);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern void __cdecl cxx_update_inline_parameters(int, SdsSymbol *, SdsSymbol *);
extern int __cdecl set_derivation_at(int, int, int, int);
extern const unsigned short *scope_stack_top;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern char str_redefinition_of_default_argument[];
extern char str_default_argument_not_at_end_of_l[];
extern char str_hidden_this_merge[];
extern char str_hidden_this_cleanup[];
void __cdecl cxx_merge_function_defaults(SdsSymbol *owning_class, SdsTypeHeader *type_header);

void __cdecl cxx_merge_function_defaults(SdsSymbol *owning_class, SdsTypeHeader *type_header)
{
  unsigned int new_function_descriptor;
  int previous_parameter_index;
  int parameter_count;
  int parameter_number;
  int parameter_index;
  int seen_default;
  int prior_default_count;
  int misplaced_default_boundary;
  SdsSymbol *previous_parameter;
  int new_default_count;
  SdsSymbol *parameter;
  char *saved_identifier;
  int skip_this;
  SdsSymbol *declaration;

  parameter_count = cxx_count_function_parameters(&new_default_count, type_header, 8u);
  if ( parameter_count < 0 )
    parameter_count = -(parameter_count + 1);
  if ( (cxx_scope_qualifier & new_default_count) != 0 )
    ccm_raw_template_message(str_operator_function_cannot_have_de);
  if ( owning_class )
  {
    saved_identifier = 0;
    if ( cxx_current_class != owning_class )
    {
      saved_identifier = backend_save_operand_text(identifier_text);
      int separator = (int)lib_strlen(identifier_text) - 1;
      while ( separator > 0 && (identifier_text[separator] != ':' || identifier_text[separator - 1] != ':') )
        --separator;

      if ( separator + 1 > 2 )
      {
        const char *member_name = identifier_text + separator + 1;
        if ( *member_name == '~' )
        {
          identifier_text[0] = '~';
          identifier_text[1] = 0;
        }
        else if ( !lib_strcmp(member_name, owning_class->name) )
          identifier_text[0] = 0;
        else
          rt_memmove(identifier_text, member_name, lib_strlen(member_name) + 1);
      }
    }
    declaration = cxx_find_matching_member_function(owning_class, type_header);
    if ( saved_identifier )
      ccm_restore_diagnostic_text(identifier_text, saved_identifier);
  }
  else
  {
    declaration = find_symbol_of_type(4u, type_header);
    if ( declaration && !current_storage_class )
    {
      previous_parameter = declaration;
      while ( previous_parameter->declared_linkage || !cxx_compare_function_types(&declaration->type_header, type_header, 2, 0) )
      {
        previous_parameter = cxx_next_same_name_in_scope(previous_parameter, 4u);
        if ( !previous_parameter )
          goto merge_defaults;
      }
      report_error_with_text(str_function_already_declared_w, (int)identifier_text);
    }
  }
merge_defaults:
  prior_default_count = 0;
  if ( declaration )
  {
    if ( header_is_function(&declaration->type_header) )
    {
      cxx_count_function_parameters(&prior_default_count, &declaration->type_header, 8u);
      if ( prior_default_count )
        previous_parameter = cxx_find_formal_parameter(parameter_count - prior_default_count, &declaration->type_header, 8u);
    }
  }
  if ( new_default_count || prior_default_count )
  {
    if ( declaration && (owning_class || cxx_symbol_scope_id(declaration) == scope_stack_top[0]) )
    {
      if ( (declaration->flags & 0x4000) != 0 && declaration->record_class == 8 )
      {
        SdsSymbol *new_parameters = (SdsSymbol *)ccm_function_descriptor(type_header);
        SdsSymbol *old_parameters = (SdsSymbol *)ccm_function_descriptor(&declaration->type_header);
        cxx_update_inline_parameters(declaration->payload, old_parameters, new_parameters);
      }
      new_function_descriptor = ccm_function_descriptor(type_header);
      set_derivation_at((int)&declaration->type_header, 0, 2, new_function_descriptor);
    }
    misplaced_default_boundary = 0;
    seen_default = 0;
    parameter_number = 0;
    declaration = (SdsSymbol *)ccm_function_descriptor(type_header);
    skip_this = 1;
    while ( 1 )
    {
      parameter = *next_parameter_record(&declaration, &declaration);
      if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      if ( skip_this && !lib_strcmp(parameter->name, str_hidden_this_merge) )
      {
        skip_this = 0;
      }
      else
      {
        ++parameter_number;
        if ( (parameter->flags & 0x4000) != 0 )
        {
          if ( parameter_count - prior_default_count < parameter_number )
          {
            ccm_raw_template_message(str_redefinition_of_default_argument);
            next_parameter_record(&previous_parameter, &previous_parameter);
          }
          seen_default = 1;
        }
        else if ( seen_default && parameter_count - prior_default_count >= parameter_number )
        {
          if ( !misplaced_default_boundary )
            ccm_raw_template_message(str_default_argument_not_at_end_of_l);
          misplaced_default_boundary = parameter_number;
        }
        else if ( parameter_count - prior_default_count < parameter_number )
        {
          parameter = declaration;
          declaration->flags |= 0x4000u;
          parameter->default_argument_slot = previous_parameter->default_argument_slot;
          next_parameter_record(&previous_parameter, &previous_parameter);
        }
      }
    }
    if ( misplaced_default_boundary )
    {
      parameter_index = 0;
      declaration = (SdsSymbol *)ccm_function_descriptor(type_header);
      skip_this = 1;
      while ( 1 )
      {
        parameter = *next_parameter_record(&declaration, &declaration);
        if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
          break;
        if ( skip_this && !lib_strcmp(parameter->name, str_hidden_this_cleanup) )
        {
          skip_this = 0;
        }
        else
        {
          previous_parameter_index = parameter_index++;
          if ( misplaced_default_boundary == previous_parameter_index )
            return;
          if ( (parameter->flags & 0x4000) != 0 )
            declaration->flags &= ~0x4000u;
        }
      }
    }
  }
}
