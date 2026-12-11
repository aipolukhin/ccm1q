/* 0042f43f cxx_class_name_text (READ: IDA. Renders class names with enclosing qualifiers into alternating 256-byte buffers so consecutive results can be consumed together.) */
#include "ccm1q_raw.h"
extern char *cxx_active_class_name_buffer __asm__("DAT_004b7710");
extern char cxx_name_buffer_a[256] __asm__("DAT_004b7510");
extern char cxx_name_buffer_b[256] __asm__("DAT_004b7610");
extern void *__cdecl cxx_push_class_scope(void *, SdsNominalRecordCandidate *) __asm__("FUN_0042efbb");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern char identifier_text __asm__("DAT_004be4e0");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_qualified_name_exceeds_255_chara_004a5a0c[] __asm__("s_qualified_name_exceeds_255_chara_004a5a0c");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char str_class_scope_separator[] __asm__("DAT_004a5a34");
char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");

char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record)
{
  int component_index;
  size_t available;
  __int16 lookup_state[34];
  char *name_component;

  if ( (class_record->flags_08 & 0x2000) == 0 )
    return class_record->name_prefix_30;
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
    name_component = (char *)(*(_DWORD *)&lookup_state[2 * component_index++ + 2] + 48);
    if ( lookup_state[0] != component_index )
      available -= 2;
    if ( lib_strlen(name_component) > available )
    {
      if ( available )
      {
        lib_strncat(&identifier_text, name_component, available);
        ccm_raw_template_message(str_qualified_name_exceeds_255_chara_004a5a0c);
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
