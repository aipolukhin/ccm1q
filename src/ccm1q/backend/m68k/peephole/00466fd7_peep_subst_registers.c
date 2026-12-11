/* 00466fd7 peep_subst_registers (READ: replaces &X& placeholders by register_names[register_shift_map[X-A]]) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char ccm1q_ref_004b87a8[256] __asm__("DAT_004b87a8");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int register_shift_map[24] __asm__("DAT_004bd400");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern char register_count __asm__("DAT_004ac10c");
char *__cdecl peep_subst_registers(char *line) __asm__("FUN_00466fd7");

char *__cdecl peep_subst_registers(char *line)
{
  char *result; // eax
  int index; // [esp+Ch] [ebp-18h]
  int letter_index; // [esp+10h] [ebp-14h]
  char *ampersand; // [esp+14h] [ebp-10h]
  char *written_end; // [esp+18h] [ebp-Ch]
  char *name_at; // [esp+18h] [ebp-Ch]
  char moved; // [esp+1Ch] [ebp-8h]
  char *rest; // [esp+20h] [ebp-4h]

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
    if ( (unsigned __int8)register_count > letter_index && ampersand[2] == 38 )
    {
      if ( moved )
      {
        lib_strncpy(written_end, rest, ampersand - rest);
        name_at = &written_end[ampersand - rest];
        rest = ampersand + 3;
      }
      else
      {
        lib_strcpy(ccm1q_ref_004b87a8, ampersand + 3);
        rest = ccm1q_ref_004b87a8;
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
