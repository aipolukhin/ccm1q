#include "compiler_abi.h"
#include "target_profile.h"

extern const SdsTargetEntry target_table[];
unsigned int compare_folded_n(char *, char *, int);
extern char m32r_target_name[];
size_t lib_strlen(const char *Str);
unsigned int ascii_lower(unsigned int);
extern char target_family_filter;
int find_target_entry(char *name)
{
  int folded_char;
  char *part_end;
  char *part_last;
  char *part_cursor;
  const char *name_cursor;
  const SdsTargetEntry *entry;
  int m32r_name;
  int index;

  entry = target_table;
  part_end = name;
  index = 0;
  m32r_name = compare_folded_n(name, m32r_target_name, 4) == 0;
  while ( *part_end && (*part_end != '/' || m32r_name) )
    ++part_end;
  if ( name + 2 > part_end )
    return -1;
  part_last = part_end - 1;
  while ( entry->name )
  {
    if ( !target_family_filter || (entry->family_filter & (unsigned char)target_family_filter) != 0 )
    {
      part_cursor = part_last;
      for ( name_cursor = entry->name + lib_strlen(entry->name); name_cursor > entry->name; )
      {
        folded_char = ascii_lower(*--name_cursor);
        if ( folded_char != ascii_lower(*part_cursor) )
          break;
        if ( name > --part_cursor )
          return index;
      }
    }
    ++index;
    ++entry;
  }
  return -1;
}
