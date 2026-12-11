/* 00485f64 ispvol (BINARY_PREFIX: strings ispvol - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_ispvol_not_ptr[] __asm__("s_ispvol_-_not_ptr_004b4bb4");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern char opt_2f __asm__("DAT_004be66f");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
int __cdecl ispvol(int type_header_address) __asm__("FUN_00485f64");

int __cdecl ispvol(int type_header_address)
{
  SdsTypeHeaderCandidate *type_header = (SdsTypeHeaderCandidate *)type_header_address;
  SdsTypeHeaderCandidate pointed_to_type;

  if ( !header_is_pointer(type_header) )
    return ccm_template_error(str_ispvol_not_ptr);
  if ( !opt_2f )
    return 1;
  ccm_header_base_step(type_header, &pointed_to_type);
  return ccm_qualifier_test(&pointed_to_type, 128, 2);
}
