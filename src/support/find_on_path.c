#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int __cdecl file_accessible(char *FileName, int AccessMode);
extern unsigned int __cdecl next_path_element(int *, char **, size_t *);
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char search_path_directory_separator[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern int __cdecl is_absolute_path(char *Str);
int __cdecl find_on_path(int access_mode, char *name, int paths, char *found_path, int path_size);

int __cdecl find_on_path(int access_mode, char *name, int paths, char *found_path, int path_size)
{
  int cursor;
  char *element;
  size_t element_length;
  signed int name_length;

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
        lib_strcpy(&found_path[element_length], search_path_directory_separator);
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
