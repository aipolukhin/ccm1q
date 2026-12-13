/* Appends to the 255-character name and emits the overlength diagnostic once per conversion operator. */
#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern int cxx_conversion_spelling_diagnosed;
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_conversion_operator_name_exceeds[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
void __cdecl cxx_append_conversion_spelling(char *spelling, const char *suffix);

void __cdecl cxx_append_conversion_spelling(char *spelling, const char *suffix)
{
  size_t remaining;

  remaining = 255 - lib_strlen(spelling);
  if ( lib_strlen(suffix) > remaining )
  {
    if ( remaining )
    {
      lib_strncat(spelling, suffix, remaining);
      if ( !cxx_conversion_spelling_diagnosed )
      {
        cxx_conversion_spelling_diagnosed = 1;
        ccm_raw_template_message(str_conversion_operator_name_exceeds);
      }
    }
  }
  else
  {
    lib_strcat(spelling, suffix);
  }
}
