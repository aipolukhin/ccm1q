#include "compiler_abi.h"
extern char member_storage_class;
extern int __cdecl parse_declared_type(unsigned int *, int, int);
int __cdecl parse_parameter_type(unsigned int *specifier_type, int declared_type, int declarator_flags);

int __cdecl parse_parameter_type(unsigned int *specifier_type, int declared_type, int declarator_flags)
{
  int result;
  char saved_storage_class;

  saved_storage_class = member_storage_class;
  member_storage_class = 89;
  result = parse_declared_type(specifier_type, declared_type, declarator_flags);
  member_storage_class = saved_storage_class;
  return result;
}
