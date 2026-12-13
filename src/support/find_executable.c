#include "compiler_abi.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char ccm1q_ref_text_exe_0[];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl find_on_path(int AccessMode, char *Source, int, char *Destination, int);
int __cdecl find_executable(char *name, int paths, char *found_path, int path_size);

int __cdecl find_executable(char *name, int paths, char *found_path, int path_size)
{
  char name_with_extension[1028];

  if ( !path_size )
    return 0;
  if ( !lib_strchr(name, 46) && lib_strlen(name) <= 0x3FE )
  {
    lib_strcpy(name_with_extension, name);
    lib_strcat(name_with_extension, ccm1q_ref_text_exe_0);
    name = name_with_extension;
  }
  return find_on_path(1, name, paths, found_path, path_size);
}
