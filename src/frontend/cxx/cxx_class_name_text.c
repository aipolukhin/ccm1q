/* Renders class names with enclosing qualifiers into alternating 256-byte buffers so consecutive results can be consumed together. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

extern char *cxx_active_class_name_buffer;
extern char cxx_name_buffer_a[256];
extern char cxx_name_buffer_b[256];
size_t lib_strlen(const char *Str);
char *lib_strncat(char *Destination, const char *Source, size_t Count);
extern char identifier_text;
char ccm_raw_template_message(char *Source);
extern char str_qualified_name_exceeds_255_chara_3[];
char *lib_strcat(char *Destination, const char *Source);
extern char str_class_scope_separator[];
char *cxx_class_name_text(SdsSymbol *class_record)
{
  int component_index;
  size_t available;
  SdsClassLookupState lookup_state;
  char *name_component;

  if ( (class_record->flags & SDS_CLASS_NESTED) == 0 )
    return class_record->name;
  if ( cxx_active_class_name_buffer == cxx_name_buffer_b )
    cxx_active_class_name_buffer = cxx_name_buffer_a;
  else
    cxx_active_class_name_buffer = cxx_name_buffer_b;
  *cxx_active_class_name_buffer = 0;
  lookup_state.depth = 0;
  cxx_push_class_scope(&lookup_state, class_record);
  *cxx_active_class_name_buffer = 0;
  component_index = 0;
  while ( lookup_state.depth > component_index )
  {
    available = 255 - lib_strlen(cxx_active_class_name_buffer);
    name_component = lookup_state.scopes[component_index++]->name;
    if ( lookup_state.depth != component_index )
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
    if ( lookup_state.depth != component_index )
      lib_strcat(cxx_active_class_name_buffer, str_class_scope_separator);
  }
  return cxx_active_class_name_buffer;
}
