/* 004664dd cxx_append_conversion_spelling (READ: IDA. Appends to the 255-character name and emits the overlength diagnostic once per conversion operator.) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern int cxx_conversion_spelling_diagnosed __asm__("DAT_004b87a0");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_conversion_operator_name_exceeds[] __asm__("s_conversion_operator_name_exceeds_004a8d48");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
void __cdecl cxx_append_conversion_spelling(char *spelling, const char *suffix) __asm__("FUN_004664dd");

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
