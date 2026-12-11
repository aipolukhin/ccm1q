/* 0041a9bd copy_number_token_text (READ: the number token's text (and its cells) copied into identifier_text, 255 characters at most) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern char identifier_text __asm__("DAT_004be4e0");
extern int replayed_token_list __asm__("DAT_004b73dc");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int scanned_token __asm__("DAT_004a2e1c");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_numeric_token_overflows_buffer[] __asm__("s_numeric_token_overflows_buffer_004a2afc");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
char *copy_number_token_text() __asm__("FUN_0041a9bd");

char *copy_number_token_text()
{
  char *result; // eax
  size_t Count; // [esp+Ch] [ebp-Ch]
  char *i; // [esp+14h] [ebp-4h]

  if ( replayed_token_list )
    return lib_strncpy(&identifier_text, *(const char **)(replayed_token_list + 16), 0x100u);
  lib_strcpy(&identifier_text, (const char *)(scanned_token + 16));
  result = *(char **)(scanned_token + 12);
  for ( i = result; i; i = *(char **)i )
  {
    Count = 255 - lib_strlen(&identifier_text);
    if ( lib_strlen(i + 4) > Count )
    {
      lib_strncat(&identifier_text, i + 4, Count);
      return (char *)ccm_raw_template_message(str_numeric_token_overflows_buffer);
    }
    lib_strcat(&identifier_text, i + 4);
    result = *(char **)i;
  }
  return result;
}
