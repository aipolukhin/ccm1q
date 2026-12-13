#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_ispvol_not_ptr[];
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
int __cdecl ispvol(int type_header_address);

int __cdecl ispvol(int type_header_address)
{
  SdsTypeHeader *type_header = (SdsTypeHeader *)type_header_address;
  SdsTypeHeader pointed_to_type;

  if ( !header_is_pointer(type_header) )
    return ccm_template_error(str_ispvol_not_ptr);
  if ( !compiler_options.honor_volatile_qualifiers )
    return 1;
  ccm_header_base_step(type_header, &pointed_to_type);
  return ccm_qualifier_test(&pointed_to_type, 128, 2);
}
