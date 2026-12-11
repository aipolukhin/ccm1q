/* 004907da set_program_path (READ: the program name as an absolute path, else found on PATH or in the working directory (find_executable), becomes the program path with its base name offset; the name's extension is cut and its base name returned) */
#include "ccm1q_raw.h"
extern char *program_path __asm__("DAT_004b586c");
extern size_t program_base_offset __asm__("DAT_004bb930");
extern int __cdecl environment_value(char *VarName) __asm__("FUN_004955f0");
extern char str_path_variable[] __asm__("DAT_004b5870");
extern int __cdecl find_executable(char *Source, int, char *, int) __asm__("FUN_00495300");
extern char found_program_path __asm__("DAT_004bb938");
extern int __cdecl is_absolute_path(char *Str) __asm__("FUN_00490b1b");
extern int __cdecl basename_offset(char *Str) __asm__("FUN_00490767");
extern char *__cdecl ccm1q_ref_004989c0(char *DstBuf, int SizeInBytes) __asm__("FUN_004989c0");
extern int __cdecl stem_end_offset(char *a1) __asm__("FUN_00490786");
extern char *__cdecl path_basename(char *Str) __asm__("FUN_004906eb");
char *__cdecl set_program_path(char *program_name) __asm__("FUN_004907da");

char *__cdecl set_program_path(char *program_name)
{
  int search_paths; // eax
  char *working_directory; // eax
  char directory_buffer[1028]; // [esp+14h] [ebp-408h] BYREF
  int name_offset; // [esp+418h] [ebp-4h]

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
      || (working_directory = ccm1q_ref_004989c0(directory_buffer, 1026), find_executable(program_name, (int)working_directory, &found_program_path, 1026), found_program_path)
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
