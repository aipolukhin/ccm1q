/* Inverse of select_section (00454ad8), from its code: a section other than the current
   one prints the region directive, section_names[section] and a newline and becomes
   current; the current one prints nothing.

   inv_select_section: from the text printed and the current section before, the section
   asked (the name found in section_names, lfind), or -1 when the text is not one. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *select_region_directive __asm__("PTR_s_REGION_004ae7c8");
extern char *select_section_names[] __asm__("DAT_004be5e0");
extern int select_current_section __asm__("DAT_004bd604");
void *lfind(const void *key, const void *base, unsigned int *count, unsigned int size, int (*compare)(const void *, const void *));

static int same_name(const void *key, const void *name)
{
  return strcmp((const char *)key, *(const char *const *)name);
}

int inv_select_section(const char *text, int current_before, int *section)
{
  static char name[256];
  unsigned int length = (unsigned int)strlen(select_region_directive), count = 8, n;
  const char *found;
  if ( !text[0] )
  {
    *section = current_before;
    return 0;
  }
  if ( strncmp(text, select_region_directive, length) || !(found = strchr(text + length, '\n')) || found[1] )
    return -1;
  n = (unsigned int)(found - (text + length));
  if ( n >= sizeof(name) )
    return -1;
  memcpy(name, text + length, n), name[n] = 0;
  found = lfind(name, select_section_names, &count, sizeof(char *), same_name);
  if ( !found || (*section = (int)((const char **)found - (const char **)select_section_names)) == current_before )
    return -1;
  (void)select_current_section;
  return 0;
}
