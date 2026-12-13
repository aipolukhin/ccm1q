#include "compiler_abi.h"

int header_is_function(SdsTypeHeader *type_header);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int ccm_template_error(char *Source);
extern char str_isfcncd_no_barg[];
int isfcncd(SdsTypeHeader *type_header)
{
  const SdsFunctionDescriptor *descriptor;

  if ( !header_is_function(type_header) )
    return 0;
  descriptor = (const SdsFunctionDescriptor *)ccm_function_descriptor(type_header);
  if ( !descriptor )
    ccm_template_error(str_isfcncd_no_barg);
  return (descriptor->flags_and_parameter_count & SDS_FUNCTION_CALLEE_POPS_ARGUMENTS) != 0;
}
