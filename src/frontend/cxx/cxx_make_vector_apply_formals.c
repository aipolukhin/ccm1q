/* Builds the derivation of the vector apply callback with two object parameters. */
#include "compiler_abi.h"
#include "type_queries.h"

SdsFunctionDescriptor *cxx_begin_function_descriptor(int use_scope_mode);
int cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes);
extern SdsTypeHeader cxx_void_pointer_type;
extern char vector_apply_formal_destination_name[4];
extern char vector_apply_formal_source_name[4];
void cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes);
SdsDerivationEntry *cxx_make_vector_apply_formals(void)
{
  int bytes_with_destination;
  int argument_bytes;
  SdsDerivationEntry *callback_derivation;
  SdsFunctionDescriptor *descriptor;

  descriptor = cxx_begin_function_descriptor(0);
  bytes_with_destination = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_formal_destination_name, 0);
  argument_bytes = cxx_append_parameter_type(&cxx_void_pointer_type, vector_apply_formal_source_name, bytes_with_destination);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  callback_derivation = allocate_derivation_table(1);
  callback_derivation->kind_or_flags = SDS_DERIVATION_FUNCTION;
  callback_derivation->polymorphic_payload = (unsigned int)descriptor;
  return callback_derivation;
}
