/* Checks overloadable operator declarations, including member-only cases, arity rules and allocation or deallocation signatures. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "scanner_tokens.h"

int header_is_function(SdsTypeHeader *type_header);
int cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
char ccm_raw_template_message(char *Source);
extern char str_member_operator_function_cannot_b[];
extern int cxx_operator_symbol;
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
int ccm_derivation_kind(SdsTypeHeader *type_header);
extern char str_class_argument_required_for_glob[];
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *cxx_current_class;
extern char str_conversion_operator_must_be_memb[];
extern char str_wrong_number_of_arguments_for_op[];
char report_error_with_text(char *Format, int);
extern char str_must_be_member_function[];
extern char identifier_text;
extern char str_invalid_return_type_for_operato[];
char *lib_strcpy(char *Destination, const char *Source);
extern char operator_placeholder_name[];
SdsTypeDescriptor *struct_descriptor(SdsTypeHeader *type_header);
int cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char str_must_be_member_function_2[];
SdsSymbol *cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
int type_base_code(SdsTypeHeader *type_header);
extern char str_second_argument_for_operat[];
extern char str_return_type_for_operator_delete_m[];
extern char str_first_argument_to_operator_delet[];
SdsSymbol *cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern char str_operator_delete_cannot_be_overlo[];
extern char str_operator_delete_can_have_at_most[];
extern char str_second_argument_to_operator_dele[];
int ccm_header_is_integer(SdsTypeHeader *type_header);
extern char str_operator_delete_takes_exactly_o[];
extern char str_return_type_for_operator_new_mus[];
extern char str_first_argument_to_operator_new_m[];
void cxx_operator_declaration(SdsSymbol *declaring_class, int method_specifier, SdsTypeHeader *declared_type)
{
  int parameter_count;
  int argument_derivation;
  int return_derivation;
  SdsTypeHeader *base_path;
  SdsTypeHeader inspected_return_type;
  SdsSymbol *parameter;
  int marked_parameters;
  SdsSymbol *formal_cursor;
  int is_current_class;

  if ( !header_is_function(declared_type) )
    return;

  parameter_count = cxx_count_function_parameters(&marked_parameters, declared_type, 0);
  if ( method_specifier == TOKEN_KEYWORD_STATIC && declaring_class && cxx_operator_symbol != TOKEN_KEYWORD_NEW && cxx_operator_symbol != TOKEN_KEYWORD_DELETE )
    ccm_raw_template_message(str_member_operator_function_cannot_b);
  if ( !declaring_class && cxx_operator_symbol != TOKEN_KEYWORD_NEW && cxx_operator_symbol != TOKEN_KEYWORD_DELETE )
  {
    formal_cursor = (SdsSymbol *)ccm_function_descriptor(declared_type);
    while ( 1 )
    {
      parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
      if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
        break;
      argument_derivation = ccm_derivation_kind(&parameter->type_header);
      if ( !argument_derivation || (argument_derivation & 8) != 0 && parameter->type_header.derivation_count == 1 )
      {
        marked_parameters = parameter->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
        if ( marked_parameters == CCM1Q_TYPE_KIND_STRUCT || marked_parameters == CCM1Q_TYPE_KIND_UNION )
          break;
      }
    }
    if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
      ccm_raw_template_message(str_class_argument_required_for_glob);
  }
  ccm_header_base_step(declared_type, &inspected_return_type);
  is_current_class = cxx_current_class == declaring_class;

  switch ( cxx_operator_symbol )
  {
    case 0:
      if ( !declaring_class )
        ccm_raw_template_message(str_conversion_operator_must_be_memb);
      break;
    case 1:
    case 2:
    case 6:
    case 8:
    case 9:
    case 10:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 33:
    case 34:
    case 37:
    case 38:
    case 44:
    case 49:
    case 50:
    case 52:
      goto check_binary_parameter_count;
    case 3:
    case 4:
    case 5:
    case 7:
      if ( parameter_count != 1 && parameter_count != 2 )
        ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
      break;
    case 11:
    case 13:
    case 15:
      if ( !declaring_class )
        report_error_with_text(str_must_be_member_function, (int)&identifier_text);
      if ( cxx_operator_symbol != 13 )
      {
check_binary_parameter_count:
        if ( parameter_count != 2 )
          ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
      }
      break;
    case 12:
    case 41:
      if ( parameter_count != 1 )
        ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
      break;
    case 31:
      if ( declaring_class )
      {
        marked_parameters = inspected_return_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
        return_derivation = ccm_derivation_kind(&inspected_return_type);
        if ( return_derivation )
          ccm_header_base_step(&inspected_return_type, &inspected_return_type);
        formal_cursor = 0;
        if ( (marked_parameters == CCM1Q_TYPE_KIND_STRUCT || marked_parameters == CCM1Q_TYPE_KIND_UNION)
          && !inspected_return_type.derivation_count
          && (!return_derivation || (return_derivation & 0xC) != 0)
          && ((return_derivation & 4) != 0
           || (formal_cursor = (SdsSymbol *)struct_descriptor(&inspected_return_type), declaring_class != formal_cursor)
           && cxx_find_member_in_class(formal_cursor, &formal_cursor, &base_path, &marked_parameters, 0) >= 0) )
        {
          if ( parameter_count != 1 )
            ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        }
        else
        {
          ccm_raw_template_message(str_invalid_return_type_for_operato);
          lib_strcpy(&identifier_text, operator_placeholder_name);
        }
      }
      else
      {
        report_error_with_text(str_must_be_member_function_2, (int)&identifier_text);
      }
      break;
    case 35:
    case 36:
      if ( parameter_count != 1 )
      {
        if ( parameter_count == 2 )
        {
          formal_cursor = cxx_find_formal_parameter(1, declared_type, 0);
          if ( type_base_code(&formal_cursor->type_header) != CCM1Q_TYPE_KIND_INT )
            ccm_raw_template_message(str_second_argument_for_operat);
        }
        else
        {
          ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        }
      }
      break;
    case TOKEN_KEYWORD_DELETE:
      if ( is_current_class && ((inspected_return_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID || inspected_return_type.derivation_count) )
        ccm_raw_template_message(str_return_type_for_operator_delete_m);
      formal_cursor = (SdsSymbol *)ccm_function_descriptor(declared_type);
      parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
      if ( parameter->record_class == SDS_SYMBOL_FORMAL_END
        || (parameter->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
        || parameter->type_header.derivation_count != 1
        || (ccm_derivation_kind(&parameter->type_header) & 4) == 0 )
      {
        ccm_raw_template_message(str_first_argument_to_operator_delet);
      }
      if ( is_current_class )
      {
        if ( declaring_class )
        {
          base_path = (SdsTypeHeader *)cxx_find_nested_tag(declaring_class, 0);
          if ( base_path )
            ccm_raw_template_message(str_operator_delete_cannot_be_overlo);
        }
      }
      if ( formal_cursor->record_class != SDS_SYMBOL_FORMAL_END )
      {
        parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( parameter->record_class != SDS_SYMBOL_FORMAL_END )
        {
          if ( declaring_class )
          {
            if ( ccm_header_is_integer(&parameter->type_header) )
            {
              parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
              if ( parameter->record_class != SDS_SYMBOL_FORMAL_END )
                ccm_raw_template_message(str_operator_delete_can_have_at_most);
            }
            else
            {
              ccm_raw_template_message(str_second_argument_to_operator_dele);
            }
          }
          else
          {
            ccm_raw_template_message(str_operator_delete_takes_exactly_o);
          }
        }
      }
      break;
    case TOKEN_KEYWORD_NEW:
      if ( is_current_class
        && ((inspected_return_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
         || inspected_return_type.derivation_count != 1
         || ccm_derivation_kind(&inspected_return_type) != 4) )
      {
        ccm_raw_template_message(str_return_type_for_operator_new_mus);
      }
      formal_cursor = (SdsSymbol *)ccm_function_descriptor(declared_type);
      parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
      if ( parameter->record_class == SDS_SYMBOL_FORMAL_END || !ccm_header_is_integer(&parameter->type_header) )
        ccm_raw_template_message(str_first_argument_to_operator_new_m);
      break;
    default:
      break;
  }
}
