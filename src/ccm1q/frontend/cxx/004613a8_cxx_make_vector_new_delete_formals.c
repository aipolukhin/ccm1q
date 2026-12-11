/* 004613a8 cxx_make_vector_new_delete_formals (READ: IDA. Builds the derivation for the synthesized construction or destruction callback.) */
#include "ccm1q_raw.h"
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate ccm1q_ref_004a8518 __asm__("DAT_004a8518");
extern char ccm1q_ref_004a86dc[4] __asm__("DAT_004a86dc");
extern SdsTypeHeaderCandidate int_type_header __asm__("DAT_004b4b68");
extern char ccm1q_ref_004a86e0[4] __asm__("DAT_004a86e0");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes) __asm__("FUN_00461316");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *table_out, int entry_count) __asm__("FUN_004297e0");
SdsDerivationEntryCandidate *__cdecl cxx_make_vector_new_delete_formals(int is_destruction) __asm__("FUN_004613a8");

SdsDerivationEntryCandidate *__cdecl cxx_make_vector_new_delete_formals(int is_destruction)
{
  int argument_bytes;
  SdsDerivationEntryCandidate *callback_derivation;
  SdsFunctionDescriptorCandidate *descriptor;

  descriptor = cxx_begin_function_descriptor(0);
  argument_bytes = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a86dc, 0);
  if ( is_destruction )
    argument_bytes = cxx_append_parameter_type(&int_type_header, ccm1q_ref_004a86e0, argument_bytes);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  allocate_derivation_table((_DWORD *)&callback_derivation, 1);
  callback_derivation->kind_or_flags = 2;
  callback_derivation->polymorphic_payload = (unsigned int)descriptor;
  return callback_derivation;
}
