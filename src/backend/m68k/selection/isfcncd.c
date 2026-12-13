#include "compiler_abi.h"
extern int header_is_function(SdsTypeHeader *type_header);
extern unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
extern int ccm_template_error(char *Source);
extern char str_isfcncd_no_barg[];
int isfcncd(SdsTypeHeader *type_header)
{
  unsigned int descriptor;

  if ( !header_is_function(type_header) )
    return 0;
  descriptor = ccm_function_descriptor(type_header);
  if ( !descriptor )
    ccm_template_error(str_isfcncd_no_barg);
  return (*(unsigned char *)(descriptor + 4) & 2) != 0;
}
