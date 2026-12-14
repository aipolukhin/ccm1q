#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "type_queries.h"
#include "options_file.h"

extern char str_ispvol_not_ptr[];
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
int pointer_access_is_volatile(SdsTypeHeader *type_header)
{
  SdsTypeHeader pointed_to_type;

  if ( !header_is_pointer(type_header) )
    report_internal_error(str_ispvol_not_ptr);
  if ( !compiler_options.honor_volatile_qualifiers )
    return 1;
  ccm_header_base_step(type_header, &pointed_to_type);
  return ccm_qualifier_test(&pointed_to_type, CCM1Q_TYPE_VOLATILE, SDS_DERIVATION_VOLATILE);
}
