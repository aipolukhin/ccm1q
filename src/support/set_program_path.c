#include "compiler_abi.h"
#include "driver_source.h"

extern char *program_path;
extern size_t program_base_offset;
extern char str_path_variable[];
extern char found_program_path[];
int basename_offset(char *Str);
char *lib_getcwd(char *DstBuf, int SizeInBytes);
int stem_end_offset(char *);
char *path_basename(char *Str);
char *set_program_path(char *program_name)
{
  char directory_buffer[1028];
  int name_offset;

  if ( is_absolute_path(program_name) && (name_offset = basename_offset(program_name)) != 0 )
  {
    program_path = program_name;
    program_base_offset = name_offset;
  }
  else
  {
    const char *search_paths = environment_value(str_path_variable);

    find_executable(program_name, search_paths, found_program_path, 1026);
    name_offset = is_absolute_path(found_program_path) ? basename_offset(found_program_path) : 0;
    if (!name_offset) {
      const char *directory = lib_getcwd(directory_buffer, 1026);
      find_executable(program_name, directory, found_program_path, 1026);
      if (is_absolute_path(found_program_path))
        name_offset = basename_offset(found_program_path);
    }
    if (name_offset) {
      program_path = found_program_path;
      program_base_offset = name_offset;
    }
  }
  name_offset = stem_end_offset(program_name);
  if ( program_name[name_offset] )
    program_name[name_offset] = 0;
  return path_basename(program_name);
}
