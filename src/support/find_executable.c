#include "compiler_abi.h"

char *lib_strcpy(char *Destination, const char *Source);
char *lib_strcat(char *Destination, const char *Source);
extern char executable_name_suffix[];
char *lib_strchr(const char *Str, int Val);
size_t lib_strlen(const char *Str);
int find_on_path(int AccessMode, char *Source, int, char *Destination, int);
int find_executable(char *name, int paths, char *found_path, int path_size)
{
  char name_with_extension[1028];

  if ( !path_size )
    return 0;
  if ( !lib_strchr(name, 46) && lib_strlen(name) <= 0x3FE )
  {
    lib_strcpy(name_with_extension, name);
    lib_strcat(name_with_extension, executable_name_suffix);
    name = name_with_extension;
  }
  return find_on_path(1, name, paths, found_path, path_size);
}
