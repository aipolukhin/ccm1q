/* Renders class names with enclosing qualifiers into alternating 256-byte buffers so consecutive results can be consumed together. */
#include "compiler_abi.h"
extern char *cxx_active_class_name_buffer;
extern char cxx_name_buffer_a[256];
extern char cxx_name_buffer_b[256];
extern void *__cdecl cxx_push_class_scope(void *, SdsSymbol *);
extern size_t __cdecl lib_strlen(const char *Str);
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern char identifier_text;
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_qualified_name_exceeds_255_chara_3[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char str_class_scope_separator[];
char *__cdecl cxx_class_name_text(SdsSymbol *class_record);

char *__cdecl cxx_class_name_text(SdsSymbol *class_record)
{
  int component_index;
  size_t available;
  short lookup_state[34];
  char *name_component;

  if ( (class_record->flags & 0x2000) == 0 )
    return class_record->name;
  if ( cxx_active_class_name_buffer == cxx_name_buffer_b )
    cxx_active_class_name_buffer = cxx_name_buffer_a;
  else
    cxx_active_class_name_buffer = cxx_name_buffer_b;
  *cxx_active_class_name_buffer = 0;
  lookup_state[0] = 0;
  cxx_push_class_scope(lookup_state, class_record);
  *cxx_active_class_name_buffer = 0;
  component_index = 0;
  while ( lookup_state[0] > component_index )
  {
    available = 255 - lib_strlen(cxx_active_class_name_buffer);
    name_component = (char *)(*(unsigned int *)&lookup_state[2 * component_index++ + 2] + 48);
    if ( lookup_state[0] != component_index )
      available -= 2;
    if ( lib_strlen(name_component) > available )
    {
      if ( available )
      {
        lib_strncat(&identifier_text, name_component, available);
        ccm_raw_template_message(str_qualified_name_exceeds_255_chara_3);
        return cxx_active_class_name_buffer;
      }
    }
    else
    {
      lib_strcat(cxx_active_class_name_buffer, name_component);
    }
    if ( lookup_state[0] != component_index )
      lib_strcat(cxx_active_class_name_buffer, str_class_scope_separator);
  }
  return cxx_active_class_name_buffer;
}
