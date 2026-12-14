#include "compiler_abi.h"
#include "type_queries.h"
#include "instruction_rules.h"

int type_fits_register(SdsTypeHeader *type_header)
{
  int type_class;
  int requires_nonregister_path;

  type_class = backend_type_class(type_header);
  backend_select_result_rule(type_class, &requires_nonregister_path);
  return requires_nonregister_path == 0;
}
