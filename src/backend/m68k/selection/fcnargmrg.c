/* Reconcile argument size and prototype information across redeclarations. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern char str_fcnargmrg_no_barg1[];
extern char str_fcnargmrg_no_barg2[];
unsigned int descriptor_class_code(unsigned int);
void ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);
extern char identifier_text;
extern char str_fcnargmrg_xxxcbp[];
unsigned int parameter_bytes(SdsFunctionDescriptor *);
int report_error_with_text(char *Format, int);
extern char differing_function_argument_size_warning;
extern char str_fcnargmrg_bad_category[];
void fcnargmrg(SdsTypeHeader *first_header, SdsTypeHeader *second_header)
{
  int category;
  int parameter_size;
  unsigned int flags_and_parameter_count;
  SdsFunctionDescriptor *descriptor;
  int first_descriptor_word;
  const SdsFunctionDescriptor *first_descriptor;
  int first_class;

  first_descriptor = (const SdsFunctionDescriptor *)ccm_function_descriptor(first_header);
  descriptor = (SdsFunctionDescriptor *)ccm_function_descriptor(second_header);
  if ( !first_descriptor )
    report_internal_error(str_fcnargmrg_no_barg1);
  if ( !descriptor )
    report_internal_error(str_fcnargmrg_no_barg2);
  first_descriptor_word = first_descriptor->flags_and_parameter_count;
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
      report_internal_error(str_fcnargmrg_xxxcbp);
      break;
    case 7:
    case 12:
    case 15:
      descriptor->flags_and_parameter_count &= ~SDS_FUNCTION_CALLEE_POPS_ARGUMENTS;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      break;
    case 32:
      descriptor->flags_and_parameter_count = SDS_FUNCTION_CALLEE_POPS_ARGUMENTS;
      break;
    case 33:
      descriptor->flags_and_parameter_count |= SDS_FUNCTION_CALLEE_POPS_ARGUMENTS;
      parameter_size = parameter_bytes(descriptor);
      ccm_set_descriptor_count(descriptor, parameter_size, &identifier_text, 1);
      break;
    case 48:
      descriptor->flags_and_parameter_count = SDS_FUNCTION_CALLEE_POPS_ARGUMENTS;
      ccm_set_descriptor_count(descriptor, (first_descriptor->flags_and_parameter_count & SDS_FUNCTION_PARAMETER_BYTES_MASK) >> SDS_FUNCTION_PARAMETER_BYTES_SHIFT, &identifier_text, 1);
      break;
    case 49:
      if ( parameter_bytes(descriptor) != (first_descriptor_word & SDS_FUNCTION_PARAMETER_BYTES_MASK) >> SDS_FUNCTION_PARAMETER_BYTES_SHIFT )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      goto set_merged_argument_count;
    case 52:
      ccm_set_descriptor_count(descriptor, (first_descriptor->flags_and_parameter_count & SDS_FUNCTION_PARAMETER_BYTES_MASK) >> SDS_FUNCTION_PARAMETER_BYTES_SHIFT, &identifier_text, 1);
      break;
    case 55:
    case 63:
      if ( (flags_and_parameter_count & SDS_FUNCTION_PARAMETER_BYTES_MASK) != (first_descriptor_word & SDS_FUNCTION_PARAMETER_BYTES_MASK) )
        report_error_with_text(&differing_function_argument_size_warning, (int)&identifier_text);
      break;
    case 56:
    case 57:
set_merged_argument_count:
      descriptor->flags_and_parameter_count |= SDS_FUNCTION_CALLEE_POPS_ARGUMENTS;
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & SDS_FUNCTION_PARAMETER_BYTES_MASK) >> SDS_FUNCTION_PARAMETER_BYTES_SHIFT, &identifier_text, 1);
      break;
    case 60:
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & SDS_FUNCTION_PARAMETER_BYTES_MASK) >> SDS_FUNCTION_PARAMETER_BYTES_SHIFT, &identifier_text, 1);
      break;
    default:
      report_internal_error(str_fcnargmrg_bad_category);
      break;
  }
}
