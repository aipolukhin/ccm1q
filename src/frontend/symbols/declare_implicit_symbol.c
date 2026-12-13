#include "compiler_abi.h"
#include "frontend_scope.h"
#include "cxx_parse_state.h"
#include "options_file.h"
#include "symbol_lookup.h"
#include "symbol_kinds.h"

int types_assignable(unsigned int *target, unsigned int *source, int mode);
char cxx_report_overload_mismatch(SdsTypeHeader *, SdsTypeHeader *);
int report_error_with_text(char *format, int);
extern char str_type_mismatch_on[];
extern char identifier_text;
int report_format_0x12(char *format, int);
int isfcncd(SdsTypeHeader *);
extern char str_inconsistent_linkage_for[];
int cxx_linkage_differs(SdsSymbol *);
extern char current_storage_class;
extern SdsScopeEntry *scope_stack_top;
SdsTypeHeader *fcnargtyp(SdsTypeHeader *, SdsTypeHeader *);
extern char str_identifier_redefined[];
extern char str_using_previous_type_for[];
unsigned int *ccm_create_internal_symbol(unsigned int *, char *name, char, int);
int ccm_new_internal_name_id(void);
int header_is_function(SdsTypeHeader *);
int ccm_install_internal_symbol(int symbol, int minimum_scope);

SdsSymbol *declare_implicit_symbol(SdsTypeHeader *type_header,
                                  int allow_local_redeclaration,
                                  int assign_internal_name)
{
  SdsTypeHeader previous_type;
  SdsSymbol *visible_symbol;
  SdsSymbol *symbol;
  int local_binding;
  unsigned int internal_name = 0;

  symbol = find_symbol_of_type(SDS_LOOKUP_AT_OR_ABOVE_FLOOR, type_header);
  if ( symbol )
  {
    if ( !scope_stack_top->scope_number
      && (symbol->record_class == SDS_SYMBOL_DEFINITION
       || symbol->record_class == SDS_SYMBOL_FUNCTION_ENTRY) )
    {
      previous_type = symbol->type_header;
      if ( !types_assignable((unsigned int *)type_header, (unsigned int *)&previous_type,
                             compiler_options.dialect != 0) )
      {
        if ( compiler_options.dialect )
          cxx_report_overload_mismatch(type_header, &previous_type);
        else if ( isfcncd(type_header) || isfcncd(&previous_type) )
          report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
        else
          report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
      }
      if ( compiler_options.dialect )
      {
        if ( cxx_linkage_differs(symbol) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          symbol->declared_linkage = current_storage_class;
      }
      return symbol;
    }

    if ( symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION
      || symbol->record_class == SDS_SYMBOL_OVERLOAD_SET )
    {
      if ( !scope_stack_top->scope_number )
        symbol->flags &= ~SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
      previous_type = symbol->type_header;
      if ( !types_assignable((unsigned int *)type_header, (unsigned int *)&previous_type,
                             compiler_options.dialect != 0) )
      {
        if ( compiler_options.dialect )
          cxx_report_overload_mismatch(type_header, &previous_type);
        else
          report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
      }
      if ( compiler_options.dialect )
      {
        if ( cxx_linkage_differs(symbol) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          symbol->declared_linkage = current_storage_class;
      }
      if ( header_is_function(type_header) && header_is_function(&previous_type) )
        type_header = fcnargtyp(&previous_type, type_header);
      else if ( !header_is_function(type_header) )
        type_header = &previous_type;
    }
    else
    {
      report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }

  visible_symbol = symbol;
  if ( scope_stack_top->scope_number )
  {
    symbol = find_symbol_of_type(SDS_LOOKUP_FILE_SCOPE_ONLY, type_header);
    if ( symbol )
    {
      if ( symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION
        || symbol->record_class == SDS_SYMBOL_DEFINITION
        || symbol->record_class == SDS_SYMBOL_FUNCTION_ENTRY )
      {
        previous_type = symbol->type_header;
        if ( !types_assignable((unsigned int *)type_header, (unsigned int *)&previous_type,
                               compiler_options.dialect != 0) )
        {
          if ( compiler_options.dialect )
            cxx_report_overload_mismatch(type_header, &previous_type);
          if ( type_header->derivation_count == 1
            && header_is_function(type_header)
            && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_INT
            && (symbol->flags & SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE)
            && scope_stack_top->scope_number != symbol->payload )
          {
            report_format_0x12(str_using_previous_type_for, (int)&identifier_text);
            type_header = &previous_type;
          }
          else
          {
            report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
          }
        }
        if ( header_is_function(type_header) && header_is_function(&previous_type) )
        {
          type_header = fcnargtyp(&previous_type, type_header);
          if ( symbol->record_class == SDS_SYMBOL_EXTERNAL_DECLARATION )
            symbol->type_header = *type_header;
        }
      }
      else if ( compiler_options.dialect && symbol->record_class == SDS_SYMBOL_TYPEDEF )
      {
        symbol = 0;
      }
      else
      {
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
      }
    }
  }

  local_binding = scope_stack_top->scope_number && !assign_internal_name;
  if ( local_binding && !symbol )
  {
    ccm_create_internal_symbol((unsigned int *)&symbol, &identifier_text,
                               SDS_SYMBOL_EXTERNAL_DECLARATION, 1);
    symbol->type_header = *type_header;
    symbol->flags |= SDS_SYMBOL_LOOKUP_RESTRICTED_TO_SCOPE;
    symbol->lookup_scope = 0;
    symbol->payload = scope_stack_top->scope_number;
    if ( compiler_options.dialect && current_storage_class && header_is_function(type_header) )
    {
      internal_name = ccm_new_internal_name_id();
      symbol->generated_label = internal_name;
    }
    ccm_install_internal_symbol((int)symbol, 1);
  }
  if ( local_binding && visible_symbol
    && visible_symbol->record_class == SDS_SYMBOL_OVERLOAD_SET
    && visible_symbol->lookup_scope == scope_stack_top->scope_number )
    return visible_symbol;

  if ( !symbol || (local_binding
    && (allow_local_redeclaration
     || find_symbol_of_type(SDS_LOOKUP_STOP_AT_FILE_SCOPE, type_header))) )
  {
    ccm_create_internal_symbol((unsigned int *)&symbol, &identifier_text,
                               local_binding ? SDS_SYMBOL_OVERLOAD_SET
                                             : SDS_SYMBOL_EXTERNAL_DECLARATION,
                               1);
    if ( internal_name )
      symbol->generated_label = internal_name;
    if ( assign_internal_name )
    {
      symbol->generated_label = ccm_new_internal_name_id();
      if ( scope_stack_top->scope_number )
      {
        symbol->lookup_scope = 0;
        ccm_install_internal_symbol((int)symbol, 1);
      }
    }
  }
  symbol->type_header = *type_header;
  if ( compiler_options.dialect && !symbol->generated_label
    && header_is_function(type_header) && symbol->declared_linkage )
    symbol->generated_label = ccm_new_internal_name_id();
  return symbol;
}
