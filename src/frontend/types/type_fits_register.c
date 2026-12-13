#include "compiler_abi.h"
extern int backend_type_class(SdsTypeHeader *type_header);
extern SdsInstructionRule *backend_select_result_rule(int type_class, int *requires_nonregister_path);
int type_fits_register(SdsTypeHeader *type_header)
{
  int type_class;
  int requires_nonregister_path;

  type_class = backend_type_class(type_header);
  backend_select_result_rule(type_class, &requires_nonregister_path);
  return requires_nonregister_path == 0;
}
