/* 00491df2 find_target_entry (READ: the first allowed target_table entry whose name ends with the name's part before '/' (folded; all of it for m32r...); -1 none or a part under two characters) */
#include "ccm1q_raw.h"
extern char *target_table __asm__("PTR_s_68000_004ab950");
extern _DWORD __cdecl compare_folded_n(char *, char *, int) __asm__("FUN_004926b4");
extern char ccm1q_ref_004b5d08[] __asm__("DAT_004b5d08");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl ascii_lower(_DWORD) __asm__("FUN_004925d0");
extern char target_family_filter __asm__("DAT_004b5cd0");
int __cdecl find_target_entry(char *name) __asm__("FUN_00491df2");

int __cdecl find_target_entry(char *name)
{
  int folded_char; // ebx
  char *part_end; // [esp+Ch] [ebp-18h]
  char *part_last; // [esp+Ch] [ebp-18h]
  char *part_cursor; // [esp+10h] [ebp-14h]
  char *name_cursor; // [esp+14h] [ebp-10h]
  char **entry; // [esp+18h] [ebp-Ch]
  BOOL m32r_name; // [esp+1Ch] [ebp-8h]
  int index; // [esp+20h] [ebp-4h]

  entry = &target_table;
  part_end = name;
  index = 0;
  m32r_name = compare_folded_n(name, ccm1q_ref_004b5d08, 4) == 0;
  while ( *part_end && (*part_end != 47 || m32r_name) )
    ++part_end;
  if ( name + 2 > part_end )
    return -1;
  part_last = part_end - 1;
  while ( *entry )
  {
    if ( !target_family_filter || (*((_BYTE *)entry + 10) & (unsigned __int8)target_family_filter) != 0 )
    {
      part_cursor = part_last;
      for ( name_cursor = &(*entry)[lib_strlen(*entry) - 1]; *entry <= name_cursor; --name_cursor )
      {
        folded_char = ascii_lower(*name_cursor);
        if ( folded_char != ascii_lower(*part_cursor) )
          break;
        if ( name > --part_cursor )
          return index;
      }
    }
    ++index;
    entry += 3;
  }
  return -1;
}
