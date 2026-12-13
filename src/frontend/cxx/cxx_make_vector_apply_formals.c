/* Builds the derivation of the vector apply callback with two object parameters. */
#include "compiler_abi.h"
extern SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode);
extern int __cdecl cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes);
extern SdsTypeHeader cxx_void_pointer_type;
extern char vector_apply_formal_destination_name[4];
extern char vector_apply_formal_source_name[4];
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *table_out, int entry_count);
SdsDerivationEntry *__cdecl cxx_make_vector_apply_formals(void);

SdsDerivationEntry *__cdecl cxx_make_vector_apply_formals(void)
{
  int bytes_with_destination;
  int argument_bytes;
  SdsDerivationEntry *callback_derivation;
  SdsFunctionDescriptor *descriptor;

  descriptor = cxx_begin_function_descriptor(0);
  bytes_with_destination = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_formal_destination_name, 0);
  argument_bytes = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_formal_source_name, bytes_with_destination);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  allocate_derivation_table((unsigned int *)&callback_derivation, 1);
  callback_derivation->kind_or_flags = 2;
  callback_derivation->polymorphic_payload = (unsigned int)descriptor;
  return callback_derivation;
}
