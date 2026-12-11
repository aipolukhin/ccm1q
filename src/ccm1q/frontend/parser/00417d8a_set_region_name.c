/* 00417d8a set_region_name (READ: a "region = name" text (-L or #pragma region): the region among the 8 names PTR_DAT_004a2770, its section name (section_names) a copy of the name, unique; the message text when invalid, else none) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char str_l_or_pragma_invalid_region[] __asm__("s_-L_or_#pragma:_invalid_region_004a2680");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char *region_names __asm__("PTR_DAT_004a2770");
extern char *section_names __asm__("DAT_004be5e0");
extern int __cdecl duplicate_string(char *Source) __asm__("FUN_00490e90");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
char *__cdecl set_region_name(int unused, char *text) __asm__("FUN_00417d8a");

char *__cdecl set_region_name(int unused, char *text)
{
  size_t region_length; // [esp+Ch] [ebp-10h]
  unsigned int j; // [esp+10h] [ebp-Ch]
  unsigned int i; // [esp+14h] [ebp-8h]
  char *equals; // [esp+18h] [ebp-4h]
  char *name_start; // [esp+18h] [ebp-4h]

  equals = lib_strchr(text, 61);
  if ( !equals || !equals[1] )
    return str_l_or_pragma_invalid_region;
  for ( region_length = equals - text;
        region_length && (text[region_length - 1] == 32 || text[region_length - 1] == 9);
        --region_length )
    ;
  if ( !region_length )
    return str_l_or_pragma_invalid_region;
  for ( i = 0; i < 8 && (lib_strncmp((&region_names)[i], text, region_length) || (&region_names)[i][region_length]); ++i )
    ;
  for ( name_start = equals + 1; *name_start == 32 || *name_start == 9; ++name_start )
    ;
  if ( !*name_start )
    return str_l_or_pragma_invalid_region;
  if ( i >= 8 )
    return str_l_or_pragma_invalid_region;
  (&section_names)[i] = (char *)duplicate_string(name_start);
  for ( j = 0; j < 8; ++j )
  {
    if ( j != i && !lib_strcmp((&section_names)[i], (&section_names)[j]) )
      return str_l_or_pragma_invalid_region;
  }
  return nullptr;
}
