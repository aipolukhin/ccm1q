/* 0046143b cxx_make_vector_apply_formals (READ: IDA. Builds the derivation of the vector apply callback with two object parameters.) */
#include "ccm1q_raw.h"
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate ccm1q_ref_004a8518 __asm__("DAT_004a8518");
extern char ccm1q_ref_004a86e4[4] __asm__("DAT_004a86e4");
extern char ccm1q_ref_004a86e8[4] __asm__("DAT_004a86e8");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes) __asm__("FUN_00461316");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *table_out, int entry_count) __asm__("FUN_004297e0");
SdsDerivationEntryCandidate *__cdecl cxx_make_vector_apply_formals(void) __asm__("FUN_0046143b");

SdsDerivationEntryCandidate *__cdecl cxx_make_vector_apply_formals(void)
{
  int bytes_with_destination;
  int argument_bytes;
  SdsDerivationEntryCandidate *callback_derivation;
  SdsFunctionDescriptorCandidate *descriptor;

  descriptor = cxx_begin_function_descriptor(0);
  bytes_with_destination = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a86e4, 0);
  argument_bytes = cxx_append_parameter_type(&ccm1q_ref_004a8518, ccm1q_ref_004a86e8, bytes_with_destination);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  allocate_derivation_table((_DWORD *)&callback_derivation, 1);
  callback_derivation->kind_or_flags = 2;
  callback_derivation->polymorphic_payload = (unsigned int)descriptor;
  return callback_derivation;
}
