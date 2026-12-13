#include "compiler_abi.h"
extern char *target_table;
extern unsigned int __cdecl compare_folded_n(char *, char *, int);
extern char ccm1q_ref_text_m32r_0[];
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned int __cdecl ascii_lower(unsigned int);
extern char target_family_filter;
int __cdecl find_target_entry(char *name);

int __cdecl find_target_entry(char *name)
{
  int folded_char;
  char *part_end;
  char *part_last;
  char *part_cursor;
  char *name_cursor;
  char **entry;
  int m32r_name;
  int index;

  entry = &target_table;
  part_end = name;
  index = 0;
  m32r_name = compare_folded_n(name, ccm1q_ref_text_m32r_0, 4) == 0;
  while ( *part_end && (*part_end != 47 || m32r_name) )
    ++part_end;
  if ( name + 2 > part_end )
    return -1;
  part_last = part_end - 1;
  while ( *entry )
  {
    if ( !target_family_filter || (*((unsigned char *)entry + 10) & (unsigned char)target_family_filter) != 0 )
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
