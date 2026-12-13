/* Prepends the indirection spelling and pointer qualifiers to the declarator text. */
#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern void __cdecl cxx_append_conversion_spelling(char *, const char *);
extern char str_cxx_conversion_pointer_const[];
extern char str_cxx_conversion_pointer_volatile[];
void __cdecl cxx_prepend_conversion_indirection(char *spelling, const char *owner_prefix, const char *indirection_spelling, char derivation_flags);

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
