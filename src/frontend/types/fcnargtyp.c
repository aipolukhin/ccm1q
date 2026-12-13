#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_fcnargtyp_no_barg1[];
extern char str_fcnargtyp_no_barg2[];
extern int __cdecl descriptor_class_code(int);
extern char str_fcnargtyp_xxxcbp[];
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern char identifier_text;
extern unsigned int __cdecl parameter_bytes(SdsFunctionDescriptor *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char differing_function_argument_size_warning;
extern char str_fcnargtyp_bad_category[];
SdsTypeHeader *__cdecl fcnargtyp(SdsTypeHeader *type_header, SdsTypeHeader *second_header);

SdsTypeHeader *__cdecl fcnargtyp(SdsTypeHeader *type_header, SdsTypeHeader *second_header)
{
  int case_code;
  SdsTypeHeader *result;
  int argument_count;
  int second_word;
  SdsFunctionDescriptor *descriptor;
  int first_descriptor_word;
  unsigned int first_descriptor;
  int first_class;

  first_descriptor = ccm_function_descriptor(type_header);
  descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(second_header);
  if ( !first_descriptor )
    ccm_template_error(str_fcnargtyp_no_barg1);
  if ( !descriptor )
    ccm_template_error(str_fcnargtyp_no_barg2);
  first_descriptor_word = *(unsigned int *)(first_descriptor + 4);
  first_class = descriptor_class_code(first_descriptor_word);
  second_word = descriptor->flags_and_parameter_count;
  case_code = descriptor_class_code(second_word) | (8 * first_class);
  switch ( case_code )
  {
    case 0:
      result = type_header;
      break;
    case 1:
      result = second_header;
      break;
    case 4:
      result = type_header;
      break;
    case 6:
    case 14:
    case 38:
    case 62:
      ccm_template_error(str_fcnargtyp_xxxcbp);
      goto keep_original_argument_type;
    case 7:
      descriptor->flags_and_parameter_count &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      result = second_header;
      break;
    case 8:
      result = type_header;
      break;
    case 9:
      result = second_header;
      break;
    case 12:
      result = type_header;
      break;
    case 15:
      result = type_header;
      break;
    case 32:
      result = type_header;
      break;
    case 33:
      descriptor->flags_and_parameter_count |= 2u;
      argument_count = parameter_bytes(descriptor);
      ccm_set_descriptor_count(descriptor, argument_count, &identifier_text, 1);
      result = second_header;
      break;
    case 36:
      result = type_header;
      break;
    case 39:
      result = second_header;
      break;
    case 48:
      result = type_header;
      break;
    case 49:
      if ( parameter_bytes(descriptor) != (first_descriptor_word & 0x1FFFCu) >> 2 )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      descriptor->flags_and_parameter_count |= 2u;
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      result = second_header;
      break;
    case 52:
      result = type_header;
      break;
    case 54:
keep_original_argument_type:
      result = type_header;
      break;
    case 55:
    case 63:
      if ( (first_descriptor_word & 0x1FFFC) != (second_word & 0x1FFFC) )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      result = second_header;
      break;
    case 56:
      result = type_header;
      break;
    case 57:
      result = type_header;
      break;
    case 60:
      result = type_header;
      break;
    default:
      result = (SdsTypeHeader *)ccm_template_error(str_fcnargtyp_bad_category);
      break;
  }
  return result;
}
