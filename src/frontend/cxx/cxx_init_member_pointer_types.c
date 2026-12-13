#include "compiler_abi.h"
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table(void);
extern SdsDerivationEntry *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeader *const *, const char *const *, int);
extern SdsTypeHeader *sizeof_result_type;
extern SdsTypeHeader cxx_member_function_pointer_address_type;
extern SdsTypeHeader cxx_member_function_pointer_adjusted_type;
extern SdsTypeHeader cxx_member_function_pointer_virtual_base_type;
extern SdsTypeHeader cxx_member_data_pointer_offset_type;
extern SdsTypeHeader cxx_member_data_pointer_virtual_base_type;
extern const char *cxx_member_pointer_field_names[];
extern void __cdecl ccm_header_base_step(SdsTypeHeader *, SdsTypeHeader *);
extern unsigned int __cdecl mark_parameters(SdsTypeHeader *);
unsigned int __cdecl cxx_init_member_pointer_types(void);

unsigned int __cdecl cxx_init_member_pointer_types(void)
{
  SdsTypeHeader function_pointer = {1, 2, -4, cxx_default_function_derivation_table()};
  SdsTypeHeader *field_types[] = {&function_pointer, sizeof_result_type, sizeof_result_type};

  /* The field names are faddr, memoff and vbpoff. Data pointers omit faddr. */
  cxx_member_function_pointer_address_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 1);
  cxx_member_function_pointer_adjusted_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 2);
  cxx_member_function_pointer_virtual_base_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 3);
  cxx_member_data_pointer_offset_type.derivation_table = cxx_make_member_pointer_record(field_types + 1, cxx_member_pointer_field_names + 1, 1);
  cxx_member_data_pointer_virtual_base_type.derivation_table = cxx_make_member_pointer_record(field_types + 1, cxx_member_pointer_field_names + 1, 2);
  ccm_header_base_step(&function_pointer, &function_pointer);
  return mark_parameters(&function_pointer);
}
