#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int *ccm_create_internal_symbol(int *, char *, char, int);
extern int copy_words8(unsigned int *, unsigned int *);
extern int allocate_member_offset(int *, SdsTypeHeader *, int, void **);
int cxx_append_parameter_type(SdsTypeHeader *, char *, int);

int cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes)
{
  int parameter_address;
  SdsSymbol *parameter = (SdsSymbol *)
      *ccm_create_internal_symbol(&parameter_address, name, SDS_SYMBOL_FRAME_OBJECT, 0);
  copy_words8((unsigned int *)&parameter->type_header, (unsigned int *)parameter_type);
  allocate_member_offset(&argument_bytes, parameter_type, 3, 0);
  return argument_bytes;
}
