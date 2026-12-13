/* The argument merge clears bit 1 in the descriptor flags at +0x08 when processing case 4. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl ccm_template_error(char *Source);
extern char str_fcnargmrg_no_barg1[];
extern char str_fcnargmrg_no_barg2[];
extern unsigned int __cdecl descriptor_class_code(unsigned int);
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern char identifier_text;
extern char str_fcnargmrg_xxxcbp[];
extern unsigned int __cdecl parameter_bytes(SdsFunctionDescriptor *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char differing_function_argument_size_warning;
extern char str_fcnargmrg_bad_category[];
void __cdecl fcnargmrg(SdsTypeHeader *first_header, SdsTypeHeader *second_header);

void __cdecl fcnargmrg(SdsTypeHeader *first_header, SdsTypeHeader *second_header)
{
  int category;
  int parameter_size;
  unsigned int flags_and_parameter_count;
  SdsFunctionDescriptor *descriptor;
  int first_descriptor_word;
  unsigned int first_descriptor;
  int first_class;

  first_descriptor = ccm_function_descriptor(first_header);
  descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(second_header);
  if ( !first_descriptor )
    ccm_template_error(str_fcnargmrg_no_barg1);
  if ( !descriptor )
    ccm_template_error(str_fcnargmrg_no_barg2);
  first_descriptor_word = *(unsigned int *)(first_descriptor + 4);
  first_class = descriptor_class_code(first_descriptor_word);
  flags_and_parameter_count = descriptor->flags_and_parameter_count;
  category = descriptor_class_code(flags_and_parameter_count) | (8 * first_class);
  switch ( category )
  {
    case 0:
    case 1:
    case 8:
    case 9:
    case 36:
    case 39:
    case 54:
      return;
    case 4:
      descriptor->declaration_flags &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      break;
    case 6:
    case 14:
    case 38:
    case 62:
      ccm_template_error(str_fcnargmrg_xxxcbp);
      break;
    case 7:
    case 12:
    case 15:
      descriptor->flags_and_parameter_count &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      break;
    case 32:
      descriptor->flags_and_parameter_count = 2;
      break;
    case 33:
      descriptor->flags_and_parameter_count |= 2u;
      parameter_size = parameter_bytes(descriptor);
      ccm_set_descriptor_count(descriptor, parameter_size, &identifier_text, 1);
      break;
    case 48:
      descriptor->flags_and_parameter_count = 2;
      ccm_set_descriptor_count(descriptor, (*(unsigned int *)(first_descriptor + 4) & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 49:
      if ( parameter_bytes(descriptor) != (first_descriptor_word & 0x1FFFCu) >> 2 )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      goto set_merged_argument_count;
    case 52:
      ccm_set_descriptor_count(descriptor, (*(unsigned int *)(first_descriptor + 4) & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 55:
    case 63:
      if ( (flags_and_parameter_count & 0x1FFFC) != (first_descriptor_word & 0x1FFFC) )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      break;
    case 56:
    case 57:
set_merged_argument_count:
      descriptor->flags_and_parameter_count |= 2u;
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 60:
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    default:
      ccm_template_error(str_fcnargmrg_bad_category);
      break;
  }
}
