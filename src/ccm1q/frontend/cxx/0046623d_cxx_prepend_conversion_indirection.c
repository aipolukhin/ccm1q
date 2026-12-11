/* 0046623d cxx_prepend_conversion_indirection (READ: IDA. Prepends the indirection spelling and pointer qualifiers to the declarator text.) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern void __cdecl cxx_append_conversion_spelling(char *, const char *) __asm__("FUN_004664dd");
extern char str_cxx_conversion_pointer_const[] __asm__("DAT_004a8ca8");
extern char str_cxx_conversion_pointer_volatile[] __asm__("DAT_004a8cac");
void __cdecl cxx_prepend_conversion_indirection(char *spelling, const char *owner_prefix, const char *indirection_spelling, char derivation_flags) __asm__("FUN_0046623d");

void __cdecl cxx_prepend_conversion_indirection(char *spelling, const char *owner_prefix, const char *indirection_spelling, char derivation_flags)
{
  char saved_spelling[256];

  lib_strcpy(saved_spelling, spelling);
  *spelling = 0;
  cxx_append_conversion_spelling(spelling, owner_prefix);
  cxx_append_conversion_spelling(spelling, indirection_spelling);
  if ( (derivation_flags & 1) != 0 )
    cxx_append_conversion_spelling(spelling, str_cxx_conversion_pointer_const);
  if ( (derivation_flags & 2) != 0 )
    cxx_append_conversion_spelling(spelling, str_cxx_conversion_pointer_volatile);
  cxx_append_conversion_spelling(spelling, saved_spelling);
}
