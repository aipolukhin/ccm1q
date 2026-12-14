#include "compiler_abi.h"
#include "declarator_types.h"
#include "symbol_lookup.h"
#include "record_copy.h"
#include "symbol_kinds.h"

int cxx_append_parameter_type(SdsTypeHeader *, char *, int);

int cxx_append_parameter_type(SdsTypeHeader *parameter_type, char *name, int argument_bytes)
{
  SdsSymbol *parameter = ccm_create_internal_symbol(name, SDS_SYMBOL_FRAME_OBJECT, 0);
  copy_type_header(&parameter->type_header, parameter_type);
  allocate_member_offset(&argument_bytes, parameter_type, SDS_LAYOUT_PARAMETER, 0);
  return argument_bytes;
}
