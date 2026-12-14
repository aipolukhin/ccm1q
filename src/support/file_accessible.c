#include "compiler_abi.h"
#include "driver_source.h"

int lib_access(const char *file_name, int access_mode);
int lib_stat(const char *file_name, struct _stat32 *status);

enum {
  CRT_FILE_TYPE_MASK = 0xf000,
  CRT_FILE_DIRECTORY = 0x4000
};

int file_accessible(const char *file_name, int access_mode)
{
  struct _stat32 status;
  if ( lib_access(file_name, 0) || (access_mode && lib_access(file_name, access_mode)) )
    return 0;
  if ( lib_stat(file_name, &status) )
    return 0;
  return (status.st_mode & CRT_FILE_TYPE_MASK) != CRT_FILE_DIRECTORY;
}
