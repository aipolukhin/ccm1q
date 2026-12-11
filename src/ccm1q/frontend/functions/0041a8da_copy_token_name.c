/* 0041a8da copy_token_name (READ: identifier_text DAT_004be4e0 from the saved token (DAT_004b73dc +0x10, strncpy 256) or the token DAT_004a2e1c's text (+0x10) and its continuation cells (+0x0c, text +4) concatenated up to 255 characters) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern char identifier_text __asm__("DAT_004be4e0");
extern int replayed_token_list __asm__("DAT_004b73dc");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int scanned_token __asm__("DAT_004a2e1c");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
char *copy_token_name() __asm__("FUN_0041a8da");

char *copy_token_name()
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
      return lib_strncat(&identifier_text, i + 4, Count);
    lib_strcat(&identifier_text, i + 4);
    result = *(char **)i;
  }
  return result;
}
