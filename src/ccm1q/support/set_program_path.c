#include "compiler_abi.h"
extern char *program_path;
extern size_t program_base_offset;
extern int __cdecl environment_value(char *VarName);
extern char str_path_variable[];
extern int __cdecl find_executable(char *Source, int, char *, int);
extern char found_program_path;
extern int __cdecl is_absolute_path(char *Str);
extern int __cdecl basename_offset(char *Str);
extern char *__cdecl lib_getcwd(char *DstBuf, int SizeInBytes);
extern int __cdecl stem_end_offset(char *);
extern char *__cdecl path_basename(char *Str);
char *__cdecl set_program_path(char *program_name);

char *__cdecl set_program_path(char *program_name)
{
  int search_paths;
  char *working_directory;
  char directory_buffer[1028];
  int name_offset;

  if ( is_absolute_path(program_name) && (name_offset = basename_offset(program_name)) != 0 )
  {
    program_path = program_name;
    program_base_offset = name_offset;
  }
  else
  {
    search_paths = environment_value(str_path_variable);
    find_executable(program_name, search_paths, &found_program_path, 1026);
    if ( found_program_path && is_absolute_path(&found_program_path) && (name_offset = basename_offset(&found_program_path)) != 0
      || (working_directory = lib_getcwd(directory_buffer, 1026), find_executable(program_name, (int)working_directory, &found_program_path, 1026), found_program_path)
      && is_absolute_path(&found_program_path)
      && (name_offset = basename_offset(&found_program_path)) != 0 )
    {
      program_path = &found_program_path;
      program_base_offset = name_offset;
    }
  }
  name_offset = stem_end_offset(program_name);
  if ( program_name[name_offset] )
    program_name[name_offset] = 0;
  return path_basename(program_name);
}
