/* 0045bbc5 cxx_init_member_pointer_types (READ: IDA uses three adjacent pointer slots at EBP-12, -8 and -4. Calls at 0045bc03–0045bc6b create five representations from faddr, memoff and vbpoff.) */
#include "ccm1q_raw.h"
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table(void) __asm__("FUN_0047f742");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_member_pointer_record(
    SdsTypeHeaderCandidate *const *, const char *const *, int) __asm__("FUN_0045e703");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_address_type __asm__("DAT_004a8078");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_adjusted_type __asm__("DAT_004a8080");
extern SdsTypeHeaderCandidate cxx_member_function_pointer_virtual_base_type __asm__("DAT_004a8088");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_offset_type __asm__("DAT_004a8090");
extern SdsTypeHeaderCandidate cxx_member_data_pointer_virtual_base_type __asm__("DAT_004a8098");
extern const char *cxx_member_pointer_field_names[] __asm__("PTR_s_faddr_004a8278");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *) __asm__("FUN_0043581d");
unsigned int __cdecl cxx_init_member_pointer_types(void) __asm__("FUN_0045bbc5");

unsigned int __cdecl cxx_init_member_pointer_types(void)
{
  SdsTypeHeaderCandidate function_pointer = {1, 2, -4, cxx_default_function_derivation_table()};
  SdsTypeHeaderCandidate *field_types[] = {&function_pointer, sizeof_result_type, sizeof_result_type};

  /* The field names are faddr, memoff and vbpoff. Data pointers omit faddr. */
  cxx_member_function_pointer_address_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 1);
  cxx_member_function_pointer_adjusted_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 2);
  cxx_member_function_pointer_virtual_base_type.derivation_table = cxx_make_member_pointer_record(field_types, cxx_member_pointer_field_names, 3);
  cxx_member_data_pointer_offset_type.derivation_table = cxx_make_member_pointer_record(field_types + 1, cxx_member_pointer_field_names + 1, 1);
  cxx_member_data_pointer_virtual_base_type.derivation_table = cxx_make_member_pointer_record(field_types + 1, cxx_member_pointer_field_names + 1, 2);
  ccm_header_base_step(&function_pointer, &function_pointer);
  return mark_parameters(&function_pointer);
}
