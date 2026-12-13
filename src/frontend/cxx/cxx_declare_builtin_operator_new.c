#include "compiler_abi.h"
extern short push_numbered_scope(void);
extern SdsFunctionDescriptor *cxx_begin_function_descriptor(int);
extern int cxx_append_parameter_type(SdsTypeHeader *, char *, int);
extern SdsTypeHeader *sizeof_result_type;
extern char cxx_operator_new_parameter_name[];
extern void cxx_end_function_descriptor(SdsFunctionDescriptor *, int);
extern void advance_counter(void);
extern int *allocate_derivation_table(int *, short);
extern int set_derivation_at(int, int, int, int);
extern int set_derivation(int, int, int, int);
extern int copy_words8(unsigned int *, unsigned int *);
extern SdsTypeHeader cxx_operator_new_type;
extern unsigned int mark_parameters(SdsTypeHeader *);
extern char *lib_strcpy(char *, const char *);
extern char identifier_text;
extern char str_operator_new_2[];
extern int declare_implicit_with_storage(SdsTypeHeader *, int, int, char);
int cxx_declare_builtin_operator_new(void)
{
  push_numbered_scope();
  SdsFunctionDescriptor *descriptor = cxx_begin_function_descriptor(0);
  int argument_bytes = cxx_append_parameter_type(sizeof_result_type, cxx_operator_new_parameter_name, 0);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  advance_counter();

  SdsTypeHeader operator_type = {1, 2, 0, 0};
  allocate_derivation_table((int *)&operator_type.derivation_table, 2);
  set_derivation_at((int)&operator_type, 0, 2, (int)descriptor);
  set_derivation((int)&operator_type, 1, 4, 0);
  copy_words8((unsigned int *)&cxx_operator_new_type, (unsigned int *)&operator_type);
  mark_parameters(&cxx_operator_new_type);
  lib_strcpy(&identifier_text, str_operator_new_2);
  return declare_implicit_with_storage(&cxx_operator_new_type, 0, 1, 2);
}
