/* Appends a component to the active identifier while reporting truncation at 255 characters. Only the low byte of EAX is typed as a result. */
#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern char identifier_text;
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_qualified_name_exceeds_255_chara[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
char __cdecl cxx_append_identifier_component(char *name_component);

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
    return ccm_raw_template_message(str_qualified_name_exceeds_255_chara);
  }
  return (char)(unsigned int)lib_strcat(&identifier_text, name_component);
}
