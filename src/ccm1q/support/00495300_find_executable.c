/* 00495300 find_executable (READ: a name without '.' given .exe, then find_on_path (mode 1) on the path list) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char ccm1q_ref_004b5e94[] __asm__("DAT_004b5e94");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl find_on_path(int AccessMode, char *Source, int, char *Destination, int) __asm__("FUN_0049539e");
int __cdecl find_executable(char *name, int paths, char *found_path, int path_size) __asm__("FUN_00495300");

int __cdecl find_executable(char *name, int paths, char *found_path, int path_size)
{
  char name_with_extension[1028]; // [esp+Ch] [ebp-404h] BYREF

  if ( !path_size )
    return 0;
  if ( !lib_strchr(name, 46) && lib_strlen(name) <= 0x3FE )
  {
    lib_strcpy(name_with_extension, name);
    lib_strcat(name_with_extension, ccm1q_ref_004b5e94);
    name = name_with_extension;
  }
  return find_on_path(1, name, paths, found_path, path_size);
}
