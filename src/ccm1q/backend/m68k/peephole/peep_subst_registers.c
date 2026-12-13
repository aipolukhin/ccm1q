#include "compiler_abi.h"
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char register_substitution_suffix_buffer[256];
extern char *register_names;
extern int register_shift_map[24];
extern size_t __cdecl lib_strlen(const char *Str);
extern char register_count;
char *__cdecl peep_subst_registers(char *line);

char *__cdecl peep_subst_registers(char *line)
{
  char *result;
  int index;
  int letter_index;
  char *ampersand;
  char *written_end;
  char *name_at;
  char moved;
  char *rest;

  moved = 0;
  written_end = line;
  rest = line;
  while ( 1 )
  {
    ampersand = lib_strchr(rest, 38);
    if ( !ampersand )
      break;
    if ( ampersand[1] < 65 || ampersand[1] >= 91 )
      letter_index = ampersand[1] - 97;
    else
      letter_index = ampersand[1] - 65;
    if ( (unsigned char)register_count > letter_index && ampersand[2] == 38 )
    {
      if ( moved )
      {
        lib_strncpy(written_end, rest, ampersand - rest);
        name_at = &written_end[ampersand - rest];
        rest = ampersand + 3;
      }
      else
      {
        lib_strcpy(register_substitution_suffix_buffer, ampersand + 3);
        rest = register_substitution_suffix_buffer;
        moved = 1;
        name_at = ampersand;
      }
      if ( ampersand[1] < 65 || ampersand[1] >= 91 )
        index = ampersand[1] - 97;
      else
        index = ampersand[1] - 65;
      lib_strcpy(name_at, (&register_names)[register_shift_map[index]]);
      written_end = &name_at[lib_strlen(name_at)];
    }
    else
    {
      lib_strncpy(written_end, rest, ampersand - rest);
      written_end += written_end - rest;
      rest = ampersand + 1;
    }
  }
  result = (char *)moved;
  if ( moved )
    return lib_strcpy(written_end, rest);
  return result;
}
