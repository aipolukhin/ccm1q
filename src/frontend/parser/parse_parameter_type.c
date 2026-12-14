#include "compiler_abi.h"
#include "declarator_types.h"

extern char member_storage_class;
int parse_parameter_type(const SdsTypeHeader *specifier_type, SdsTypeHeader *declared_type, int declarator_flags)
{
  int result;
  char saved_storage_class;

  saved_storage_class = member_storage_class;
  member_storage_class = 89;
  result = parse_declared_type(specifier_type, declared_type, declarator_flags);
  member_storage_class = saved_storage_class;
  return result;
}
