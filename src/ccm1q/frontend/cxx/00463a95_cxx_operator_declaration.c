/* 00463a95 cxx_operator_declaration (READ: IDA. Checks overloadable operator declarations, including member-only cases, arity rules and allocation or deallocation signatures.) */
#include "ccm1q_raw.h"
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_member_operator_function_cannot_b[] __asm__("s_member_operator_function_cannot_b_004a8904");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern char str_class_argument_required_for_glob[] __asm__("s_class_argument_required_for_glob_004a8930");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern char str_conversion_operator_must_be_memb[] __asm__("s_conversion_operator_must_be_memb_004a895c");
extern char str_wrong_number_of_arguments_for_op[] __asm__("s_wrong_number_of_arguments_for_op_004a88b0");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_must_be_member_function[] __asm__("s_'%s'_must_be_member_function_004a8b90");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_invalid_return_type_for_operato[] __asm__("s_invalid_return_type_for_'operato_004a8b5c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_operator[] __asm__("s_operator?_004a8b84");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern char str_must_be_member_function_004a8b3c[] __asm__("s_'%s'_must_be_member_function_004a8b3c");
extern SdsNominalRecordCandidate *__cdecl cxx_find_formal_parameter(int formal_index, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_004303ee");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern char str_second_argument_for_operat[] __asm__("s_second_argument_for_++/--_operat_004a8b08");
extern char str_return_type_for_operator_delete_m[] __asm__("s_return_type_for_operator_delete_m_004a89e8");
extern char str_first_argument_to_operator_delet[] __asm__("s_first_argument_to_operator_delet_004a8a18");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern char str_operator_delete_cannot_be_overlo[] __asm__("s_operator_delete_cannot_be_overlo_004a8a4c");
extern char str_operator_delete_can_have_at_most[] __asm__("s_operator_delete_can_have_at_most_004a8ad8");
extern char str_second_argument_to_operator_dele[] __asm__("s_second_argument_to_operator_dele_004a8aa4");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern char str_operator_delete_takes_exactly_o[] __asm__("s_::operator_delete_takes_exactly_o_004a8a74");
extern char str_return_type_for_operator_new_mus[] __asm__("s_return_type_for_operator_new_mus_004a8988");
extern char str_first_argument_to_operator_new_m[] __asm__("s_first_argument_to_operator_new_m_004a89b8");
char __cdecl cxx_operator_declaration(SdsNominalRecordCandidate *declaring_class, int method_specifier, SdsTypeHeaderCandidate *declared_type) __asm__("FUN_00463a95");

char __cdecl cxx_operator_declaration(SdsNominalRecordCandidate *declaring_class, int method_specifier, SdsTypeHeaderCandidate *declared_type)
{
  int result_code;
  int parameter_count;
  int argument_derivation;
  int return_derivation;
  SdsTypeHeaderCandidate *base_path;
  SdsTypeHeaderCandidate inspected_return_type;
  SdsNominalRecordCandidate *parameter;
  int marked_parameters;
  SdsNominalRecordCandidate *formal_cursor;
  BOOL is_current_class;

  result_code = header_is_function(declared_type);
  if ( result_code )
  {
    parameter_count = cxx_count_function_parameters(&marked_parameters, declared_type, 0);
    if ( method_specifier == 89 && declaring_class && cxx_operator_symbol != 117 && cxx_operator_symbol != 114 )
      ccm_raw_template_message(str_member_operator_function_cannot_b);
    if ( !declaring_class && cxx_operator_symbol != 117 && cxx_operator_symbol != 114 )
    {
      formal_cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(declared_type);
      while ( 1 )
      {
        parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( parameter->record_class_14 == 115 )
          break;
        argument_derivation = ccm_derivation_kind(&parameter->type_header_18);
        if ( !argument_derivation || (argument_derivation & 8) != 0 && parameter->type_header_18.derivation_count == 1 )
        {
          marked_parameters = parameter->type_header_18.kind_qualifiers & 0xF;
          if ( marked_parameters == 10 || marked_parameters == 12 )
            break;
        }
      }
      if ( parameter->record_class_14 == 115 )
        ccm_raw_template_message(str_class_argument_required_for_glob);
    }
    ccm_header_base_step(declared_type, &inspected_return_type);
    is_current_class = cxx_current_class == declaring_class;
    LOBYTE(result_code) = cxx_operator_symbol;
    switch ( cxx_operator_symbol )
    {
      case 0:
        if ( !declaring_class )
          LOBYTE(result_code) = ccm_raw_template_message(str_conversion_operator_must_be_memb);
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
        goto LABEL_86;
      case 3:
      case 4:
      case 5:
      case 7:
        if ( parameter_count != 1 && parameter_count != 2 )
          LOBYTE(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        break;
      case 11:
      case 13:
      case 15:
        if ( !declaring_class )
          LOBYTE(result_code) = report_error_with_text(str_must_be_member_function, (int)&identifier_text);
        if ( cxx_operator_symbol != 13 )
        {
LABEL_86:
          if ( parameter_count != 2 )
            LOBYTE(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        }
        break;
      case 12:
      case 41:
        if ( parameter_count != 1 )
          LOBYTE(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
        break;
      case 31:
        if ( declaring_class )
        {
          marked_parameters = inspected_return_type.kind_qualifiers & 0xF;
          return_derivation = ccm_derivation_kind(&inspected_return_type);
          if ( return_derivation )
            ccm_header_base_step(&inspected_return_type, &inspected_return_type);
          formal_cursor = nullptr;
          if ( (marked_parameters == 10 || marked_parameters == 12)
            && (LOBYTE(result_code) = inspected_return_type.derivation_count) == 0
            && (!return_derivation || (return_derivation & 0xC) != 0)
            && ((return_derivation & 4) != 0
             || (formal_cursor = (SdsNominalRecordCandidate *)struct_descriptor(&inspected_return_type), declaring_class != formal_cursor)
             && (result_code = cxx_find_member_in_class(formal_cursor, &formal_cursor, &base_path, &marked_parameters, 0),
                 result_code >= 0)) )
          {
            if ( parameter_count != 1 )
              LOBYTE(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
          }
          else
          {
            ccm_raw_template_message(str_invalid_return_type_for_operato);
            LOBYTE(result_code) = (unsigned __int8)(unsigned int)lib_strcpy(&identifier_text, str_operator);
          }
        }
        else
        {
          LOBYTE(result_code) = report_error_with_text(str_must_be_member_function_004a8b3c, (int)&identifier_text);
        }
        break;
      case 35:
      case 36:
        if ( parameter_count != 1 )
        {
          if ( parameter_count == 2 )
          {
            formal_cursor = cxx_find_formal_parameter(1, declared_type, 0);
            result_code = type_base_code(&formal_cursor->type_header_18);
            if ( result_code != 4 )
              LOBYTE(result_code) = ccm_raw_template_message(str_second_argument_for_operat);
          }
          else
          {
            LOBYTE(result_code) = ccm_raw_template_message(str_wrong_number_of_arguments_for_op);
          }
        }
        break;
      case 114:
        if ( is_current_class && ((inspected_return_type.kind_qualifiers & 0xF) != 1 || inspected_return_type.derivation_count) )
          ccm_raw_template_message(str_return_type_for_operator_delete_m);
        formal_cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(declared_type);
        parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( parameter->record_class_14 == 115
          || (parameter->type_header_18.kind_qualifiers & 0xF) != 1
          || parameter->type_header_18.derivation_count != 1
          || (ccm_derivation_kind(&parameter->type_header_18) & 4) == 0 )
        {
          ccm_raw_template_message(str_first_argument_to_operator_delet);
        }
        if ( is_current_class )
        {
          if ( declaring_class )
          {
            base_path = (SdsTypeHeaderCandidate *)cxx_find_nested_tag(declaring_class, 0);
            if ( base_path )
              ccm_raw_template_message(str_operator_delete_cannot_be_overlo);
          }
        }
        result_code = formal_cursor->record_class_14;
        if ( result_code != 115 )
        {
          parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
          result_code = parameter->record_class_14;
          if ( result_code != 115 )
          {
            if ( declaring_class )
            {
              if ( ccm_header_is_integer(&parameter->type_header_18) )
              {
                parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
                result_code = parameter->record_class_14;
                if ( result_code != 115 )
                  LOBYTE(result_code) = ccm_raw_template_message(str_operator_delete_can_have_at_most);
              }
              else
              {
                LOBYTE(result_code) = ccm_raw_template_message(str_second_argument_to_operator_dele);
              }
            }
            else
            {
              LOBYTE(result_code) = ccm_raw_template_message(str_operator_delete_takes_exactly_o);
            }
          }
        }
        break;
      case 117:
        if ( is_current_class
          && ((inspected_return_type.kind_qualifiers & 0xF) != 1
           || inspected_return_type.derivation_count != 1
           || ccm_derivation_kind(&inspected_return_type) != 4) )
        {
          ccm_raw_template_message(str_return_type_for_operator_new_mus);
        }
        formal_cursor = (SdsNominalRecordCandidate *)ccm_function_descriptor(declared_type);
        parameter = *next_parameter_record(&formal_cursor, &formal_cursor);
        if ( parameter->record_class_14 == 115 || (result_code = ccm_header_is_integer(&parameter->type_header_18)) == 0 )
          LOBYTE(result_code) = ccm_raw_template_message(str_first_argument_to_operator_new_m);
        break;
      default:
        LOBYTE(result_code) = cxx_operator_symbol;
        break;
    }
  }
  return result_code;
}
