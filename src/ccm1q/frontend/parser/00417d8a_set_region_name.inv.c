/* Inverse of set_region_name (00417d8a), from its code: in the text the first "=" with
   something after it; the region before it (trailing blanks off, not empty) one of the 8
   names (PTR_DAT_004a2770, the first equal); the name after it (leading blanks off, not
   empty); the region's section name (section_names DAT_004be5e0) set to its copy
   (duplicate_string), then any other section with the same name; each failure the message
   text (s_-L_or_#pragma:_invalid_region), else none.  So the text (the caller's, read
   after), the trace (the one copy, its value) and the value are a member when the code
   run on them gives the copy, the section name now and the value
   (inv_set_region_name_member: 1, or 0; -1 a section name none, as strcmp would fault). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char invalid_region_text[] __asm__("s_-L_or_#pragma:_invalid_region_004a2680");
extern char *region_names_set[8] __asm__("PTR_DAT_004a2770");
extern char *section_names_set[8] __asm__("DAT_004be5e0");
int inv_set_region_name_member(const char *text, const char *value, const InvDriverCall *calls, int count)
{
  const char *equals = strchr(text, '='), *name;
  unsigned int length, i, j;
  if ( !equals || !equals[1] )
    return !count && value == invalid_region_text;
  for ( length = (unsigned int)(equals - text); length && (text[length - 1] == ' ' || text[length - 1] == '\t'); --length )
    ;
  if ( !length )
    return !count && value == invalid_region_text;
  for ( i = 0; i < 8 && (strncmp(region_names_set[i], text, length) || region_names_set[i][length]); ++i )
    ;
  for ( name = equals + 1; *name == ' ' || *name == '\t'; ++name )
    ;
  if ( !*name || i >= 8 )
    return !count && value == invalid_region_text;
  if ( count != 1 || calls[0].kind != INV_DRIVER_DUPLICATE || calls[0].a != (unsigned int)name || (unsigned int)section_names_set[i] != calls[0].value )
    return 0;
  for ( j = 0; j < 8; ++j )
  {
    if ( !section_names_set[j] )
      return -1;
    if ( j != i && !strcmp(section_names_set[i], section_names_set[j]) )
      return value == invalid_region_text;
  }
  return !value;
}
