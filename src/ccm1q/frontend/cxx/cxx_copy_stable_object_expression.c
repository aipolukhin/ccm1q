/* Copies an implicit object expression after checking it is safe to evaluate again. */
#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl has_side_effects(int);
extern SdsExpression *__cdecl copy_expression_tree(unsigned int *);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_cpythis[];
SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);

SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression)
{
  int has_effects;
  char saved_option;

  saved_option = compiler_options.honor_volatile_qualifiers;
  compiler_options.honor_volatile_qualifiers = 1;
  has_effects = has_side_effects((int)object_expression);
  compiler_options.honor_volatile_qualifiers = saved_option;
  if ( !has_effects )
    return copy_expression_tree(object_expression);
  /* Internal diagnostic 0x229 terminates through the compiler exit routine. */
  ccm_template_error(str_cpythis);
}
