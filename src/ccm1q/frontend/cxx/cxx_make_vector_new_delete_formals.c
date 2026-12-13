/* Builds the derivation for the synthesized construction or destruction callback. */
#include "compiler_abi.h"
extern SdsFunctionDescriptor *__cdecl cxx_begin_function_descriptor(int use_scope_mode);
extern int __cdecl cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes);
extern SdsTypeHeader cxx_void_pointer_type;
extern char vector_allocation_formal_object_name[4];
extern SdsTypeHeader int_type_header;
extern char vector_allocation_formal_count_name[4];
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *table_out, int entry_count);
SdsDerivationEntry *__cdecl cxx_make_vector_new_delete_formals(int is_destruction);

SdsDerivationEntry *__cdecl cxx_make_vector_new_delete_formals(int is_destruction)
{
  int argument_bytes;
  SdsDerivationEntry *callback_derivation;
  SdsFunctionDescriptor *descriptor;

  descriptor = cxx_begin_function_descriptor(0);
  argument_bytes = cxx_append_parameter_type(&cxx_void_pointer_type, vector_allocation_formal_object_name, 0);
  if ( is_destruction )
    argument_bytes = cxx_append_parameter_type(&int_type_header, vector_allocation_formal_count_name, argument_bytes);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  allocate_derivation_table((unsigned int *)&callback_derivation, 1);
  callback_derivation->kind_or_flags = 2;
  callback_derivation->polymorphic_payload = (unsigned int)descriptor;
  return callback_derivation;
}
