/* Resolve a drive-relative or rooted source path against the DOS
 * current directory. Allocate for results that need more than the shared
 * path buffer including separator and terminator space. */
#include "compiler_abi.h"
extern int __cdecl drive_letter_number(char *path, int require_bare_drive);
extern char *__cdecl lib_getdcwd(int drive, char *buffer, int size);
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl lib_getdrive(void);
extern void *__cdecl checked_malloc(size_t Size);
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char joined_path_buffer[1032];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
char *__cdecl join_drive_path(char *prefix, size_t prefix_length, char *path);

char *__cdecl join_drive_path(char *prefix, size_t prefix_length, char *path)
{
  int drive;
  size_t bytes_needed;
  char *joined;
  char drive_directory[1028]; /* One buffer at [ebp-408h] in the original frame. */
  size_t path_length;

  drive = drive_letter_number(path, 0);
  if ( drive )
  {
    if ( path[2] == '/' || path[2] == '\\' )
    {
      prefix_length = 0;
    }
    else
    {
      if ( !lib_getdcwd(drive, drive_directory, 1026) )
        return 0;
      prefix = drive_directory;
      prefix_length = lib_strlen(drive_directory);
      path += 2;
    }
  }
  else if ( *path == '/' || *path == '\\' )
  {
    drive_directory[0] = lib_getdrive() + '@';
    lib_strcpy(drive_directory + 1, ":\\");
    prefix = drive_directory;
    prefix_length = 3;
    ++path;
  }
  path_length = lib_strlen(path);
  bytes_needed = prefix_length + path_length + 2;
  if ( bytes_needed > 0x402 )
  {
    joined = (char *)checked_malloc(bytes_needed);
    if ( !joined )
      return 0;
    lib_strncpy(joined, prefix, prefix_length);
  }
  else
  {
    joined = joined_path_buffer;
    lib_strncpy(joined_path_buffer, prefix, prefix_length);
  }
  if ( prefix_length && *path && joined[prefix_length - 1] != ':' && joined[prefix_length - 1] != '/' && joined[prefix_length - 1] != '\\' )
    joined[prefix_length++] = '\\';
  lib_strcpy(&joined[prefix_length], path);
  return joined;
}
