/* 0042eef0 cxx_append_identifier_component (READ: IDA. Appends a component to the active identifier while reporting truncation at 255 characters. Only the low byte of EAX is typed as a result.) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char identifier_text __asm__("DAT_004be4e0");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_qualified_name_exceeds_255_chara_004a59d4[] __asm__("s_qualified_name_exceeds_255_chara_004a59d4");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");

char __cdecl cxx_append_identifier_component(char *name_component)
{
  size_t component_length;
  size_t available;

  available = 255 - lib_strlen(&identifier_text);
  component_length = lib_strlen(name_component);
  if ( component_length > available )
  {
    if ( !available )
      return (char)component_length;
    lib_strncat(&identifier_text, name_component, available);
    return ccm_raw_template_message(str_qualified_name_exceeds_255_chara_004a59d4);
  }
  return (char)(unsigned int)lib_strcat(&identifier_text, name_component);
}
