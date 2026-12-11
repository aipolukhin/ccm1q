/* 0049539e find_on_path (READ: an absolute name copied when accessible; a relative one tried in each element of the ';' path list with '/', the first accessible kept; the value the cursor after its element) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl file_accessible(char *FileName, int AccessMode) __asm__("FUN_0049554e");
extern _DWORD __cdecl next_path_element(int *, char **, size_t *) __asm__("FUN_004954e2");
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern char ccm1q_ref_004b5e9c[] __asm__("DAT_004b5e9c");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern BOOL __cdecl is_absolute_path(char *Str) __asm__("FUN_00490b1b");
int __cdecl find_on_path(int access_mode, char *name, int paths, char *found_path, int path_size) __asm__("FUN_0049539e");

int __cdecl find_on_path(int access_mode, char *name, int paths, char *found_path, int path_size)
{
  int cursor; // [esp+Ch] [ebp-10h] BYREF
  char *element; // [esp+10h] [ebp-Ch] BYREF
  size_t element_length; // [esp+14h] [ebp-8h] BYREF
  signed int name_length; // [esp+18h] [ebp-4h]

  name_length = lib_strlen(name);
  if ( is_absolute_path(name) )
  {
    if ( file_accessible(name, access_mode) && name_length < path_size )
    {
      lib_strcpy(found_path, name);
      return 0;
    }
    else
    {
      *found_path = 0;
      return 0;
    }
  }
  else
  {
    cursor = paths;
    while ( cursor )
    {
      next_path_element(&cursor, &element, &element_length);
      *found_path = 0;
      if ( element_length && (int)(element_length + 1) < path_size )
      {
        lib_strncpy(found_path, element, element_length);
        lib_strcpy(&found_path[element_length], ccm1q_ref_004b5e9c);
      }
      if ( lib_strlen(found_path) + name_length < path_size )
      {
        lib_strcat(found_path, name);
        if ( file_accessible(found_path, access_mode) )
          return cursor;
      }
    }
    *found_path = 0;
    return cursor;
  }
}
