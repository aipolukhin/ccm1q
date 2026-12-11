/* 00490e90 duplicate_string (READ: a copy of a string in a block of its length plus one (malloc_or_fatal, strcpy); none for none) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl malloc_or_fatal(size_t Size) __asm__("FUN_004924d0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
char *__cdecl duplicate_string(char *text) __asm__("FUN_00490e90");

char *__cdecl duplicate_string(char *text)
{
  size_t length; // eax
  char *copy; // eax

  if ( !text )
    return nullptr;
  length = lib_strlen(text);
  copy = (char *)malloc_or_fatal(length + 1);
  return lib_strcpy(copy, text);
}
