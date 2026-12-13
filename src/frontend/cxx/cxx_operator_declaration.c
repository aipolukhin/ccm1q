/* Checks overloadable operator declarations, including member-only cases, arity rules and allocation or deallocation signatures. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_member_operator_function_cannot_b[];
extern int cxx_operator_symbol;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern char str_class_argument_required_for_glob[];
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsSymbol *cxx_current_class;
extern char str_conversion_operator_must_be_memb[];
extern char str_wrong_number_of_arguments_for_op[];
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_must_be_member_function[];
extern char identifier_text;
extern char str_invalid_return_type_for_operato[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_operator[];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char str_must_be_member_function_2[];
extern SdsSymbol *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeader *function_type, unsigned int flags);
extern int __cdecl type_base_code(SdsTypeHeader *type_header);
extern char str_second_argument_for_operat[];
extern char str_return_type_for_operator_delete_m[];
extern char str_first_argument_to_operator_delet[];
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern char str_operator_delete_cannot_be_overlo[];
extern char str_operator_delete_can_have_at_most[];
extern char str_second_argument_to_operator_dele[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern char str_operator_delete_takes_exactly_o[];
extern char str_return_type_for_operator_new_mus[];
extern char str_first_argument_to_operator_new_m[];
char __cdecl cxx_operator_declaration(SdsSymbol *declaring_class, int method_specifier, SdsTypeHeader *declared_type);

char __cdecl cxx_operator_declaration(SdsSymbol *declaring_class, int method_specifier, SdsTypeHeader *declared_type)
{
  int result_code;
  int parameter_count;
  int argument_derivation;
  int return_derivation;
  SdsTypeHeader *base_path;
  SdsTypeHeader inspected_return_type;
  SdsSymbol *parameter;
  int marked_parameters;
  SdsSymbol *formal_cursor;
  int is_current_class;

  result_code = header_is_function(declared_type);
  if ( result_code )
  {
    parameter_count = cxx_count_function_parameters(&marked_parameters, declared_type, 0);
    if ( method_specifier == 89 && declaring_class && cxx_operator_symbol != 117 && cxx_operator_symbol != 114 )
      ccm_raw_template_message(str_member_operator_function_cannot_b);
    if ( !declaring_class && cxx_operator_symbol != 117 && cxx_operator_symbol != 114 )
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
          if ( marked_parameters == 10 || marked_parameters == 12 )
            break;
        }
      }
      if ( parameter->record_class == SDS_SYMBOL_FORMAL_END )
        ccm_raw_template_message(str_class_argument_required_for_glob);
    }
    ccm_header_base_step(declared_type, &inspected_return_type);
    is_current_class = cxx_current_class == declaring_class;
    CCM1Q_LOW_U8(result_code) = cxx_operator_symbol;
    switch ( cxx_operator_symbol )
    {
      case 0:
        if ( !declaring_class )
          CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_conversion_operator_must_be_memb);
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
          CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        break;
      case 11:
      case 13:
      case 15:
        if ( !declaring_class )
          CCM1Q_LOW_U8(result_code) = report_error_with_text(str_must_be_member_function, (int)&identifier_text);
        if ( cxx_operator_symbol != 13 )
        {
check_binary_parameter_count:
          if ( parameter_count != 2 )
            CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        }
        break;
      case 12:
      case 41:
        if ( parameter_count != 1 )
          CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        break;
      case 31:
        if ( declaring_class )
        {
          marked_parameters = inspected_return_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
          return_derivation = ccm_derivation_kind(&inspected_return_type);
          if ( return_derivation )
            ccm_header_base_step(&inspected_return_type, &inspected_return_type);
          formal_cursor = 0;
          if ( (marked_parameters == 10 || marked_parameters == 12)
            && (CCM1Q_LOW_U8(result_code) = inspected_return_type.derivation_count) == 0
            && (!return_derivation || (return_derivation & 0xC) != 0)
            && ((return_derivation & 4) != 0
             || (formal_cursor = (SdsSymbol *)struct_descriptor(&inspected_return_type), declaring_class != formal_cursor)
             && (result_code = cxx_find_member_in_class(formal_cursor, &formal_cursor, &base_path, &marked_parameters, 0),
                 result_code >= 0)) )
          {
            if ( parameter_count != 1 )
              CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
          }
          else
          {
            ccm_raw_template_message(str_invalid_return_type_for_operato);
            CCM1Q_LOW_U8(result_code) = (unsigned char)(unsigned int)lib_strcpy(&identifier_text, str_operator);
          }
        }
        else
        {
          CCM1Q_LOW_U8(result_code) = report_error_with_text(str_must_be_member_function_2, (int)&identifier_text);
        }
        break;
      case 35:
      case 36:
        if ( parameter_count != 1 )
        {
          if ( parameter_count == 2 )
          {
            formal_cursor = cxx_find_formal_parameter(1, declared_type, 0);
            result_code = type_base_code(&formal_cursor->type_header);
            if ( result_code != 4 )
              CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_second_argument_for_operat);
          }
          else
          {
            CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
          }
        }
        break;
      case 114:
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
        result_code = formal_cursor->record_class;
        if ( result_code != 115 )
        {
          parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
          result_code = parameter->record_class;
          if ( result_code != 115 )
          {
            if ( declaring_class )
            {
              if ( ccm_header_is_integer(&parameter->type_header) )
              {
                parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
                result_code = parameter->record_class;
                if ( result_code != 115 )
                  CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_operator_delete_can_have_at_most);
              }
              else
              {
                CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_second_argument_to_operator_dele);
              }
            }
            else
            {
              CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_operator_delete_takes_exactly_o);
            }
          }
        }
        break;
      case 117:
        if ( is_current_class
          && ((inspected_return_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK) != CCM1Q_TYPE_KIND_VOID
           || inspected_return_type.derivation_count != 1
           || ccm_derivation_kind(&inspected_return_type) != 4) )
        {
          ccm_raw_template_message(str_return_type_for_operator_new_mus);
        }
        formal_cursor = (SdsSymbol *)ccm_function_descriptor(declared_type);
        parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( parameter->record_class == SDS_SYMBOL_FORMAL_END || (result_code = ccm_header_is_integer(&parameter->type_header)) == 0 )
          CCM1Q_LOW_U8(result_code) = ccm_raw_template_message(str_first_argument_to_operator_new_m);
        break;
      default:
        CCM1Q_LOW_U8(result_code) = cxx_operator_symbol;
        break;
    }
  }
  return result_code;
}
