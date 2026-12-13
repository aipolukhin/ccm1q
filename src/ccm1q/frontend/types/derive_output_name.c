#include "compiler_abi.h"
extern char *__cdecl path_basename(char *Str);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char derived_output_name[52];
extern int __cdecl stem_end_offset(char *);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern unsigned int __cdecl paths_differ(char *, char *);
char *__cdecl derive_output_name(char *input_name, char *suffix);

char *__cdecl derive_output_name(char *input_name, char *suffix)
{
  char *input_base;
  char *input_base_again;

  input_base = path_basename(input_name);
  lib_strcpy(derived_output_name, input_base);
  derived_output_name[stem_end_offset(derived_output_name)] = 0;
  lib_strcat(derived_output_name, suffix);
  input_base_again = path_basename(input_name);
  if ( paths_differ(input_base_again, derived_output_name) )
    return derived_output_name;
  else
    return 0;
}
