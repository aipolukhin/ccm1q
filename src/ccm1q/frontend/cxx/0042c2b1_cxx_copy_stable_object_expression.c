/* 0042c2b1 cxx_copy_stable_object_expression (READ: IDA. Copies an implicit object expression after checking it is safe to evaluate again.) */
#include "ccm1q_raw.h"
extern char opt_2f __asm__("DAT_004be66f");
extern int __cdecl has_side_effects(int) __asm__("FUN_0040b7cf");
extern SdsNodeCandidate *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_cpythis[] __asm__("s_cpythis_004a5794");
SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");

SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression)
{
  int has_effects;
  char saved_option;

  saved_option = opt_2f;
  opt_2f = 1;
  has_effects = has_side_effects((int)object_expression);
  opt_2f = saved_option;
  if ( !has_effects )
    return copy_expression_tree(object_expression);
  /* Internal diagnostic 0x229 terminates through the compiler exit routine. */
  ccm_template_error(str_cpythis);
}
