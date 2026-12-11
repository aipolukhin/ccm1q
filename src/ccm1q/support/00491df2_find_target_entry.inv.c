/* Inverse of find_target_entry (00491df2), from its code: the name's part before its first
   '/' (all of it for a name beginning "m32r", folded); under two characters -1; else the
   index of the first entry of target_table (12 bytes, ended by one without a name) allowed
   by target_family_filter (none, or a common bit with byte +10) whose name ends with that
   part, folded (ascii_lower); -1 none.  So the value is a member when that entry has the
   part as its folded suffix and no earlier allowed one has (inv_find_target_entry_holds: 1,
   or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned int target_table_find[] __asm__("PTR_s_68000_004ab950");
extern unsigned char target_family_filter_find __asm__("DAT_004b5cd0");

static int folded(int c)
{
  return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static int ends_with(const char *name, const char *part, int length)
{
  int n = (int)strlen(name), k;
  if ( n < length )
    return 0;
  for ( k = 0; k < length; ++k )
    if ( folded((unsigned char)name[n - 1 - k]) != folded((unsigned char)part[length - 1 - k]) )
      return 0;
  return 1;
}

int inv_find_target_entry_holds(const char *name, int value)
{
  int m32r = folded(name[0]) == 'm' && name[1] == '3' && name[2] == '2' && folded(name[3]) == 'r', length, k;
  const char *slash = m32r ? 0 : strchr(name, '/');
  length = slash ? (int)(slash - name) : (int)strlen(name);
  if ( length < 2 )
    return value == -1;
  for ( k = 0; target_table_find[3 * k]; ++k )
  {
    const unsigned char *entry = (const unsigned char *)&target_table_find[3 * k];
    if ( target_family_filter_find && !(entry[10] & target_family_filter_find) )
      continue;
    if ( ends_with((const char *)target_table_find[3 * k], name, length) )
      return value == k;
  }
  return value == -1;
}
