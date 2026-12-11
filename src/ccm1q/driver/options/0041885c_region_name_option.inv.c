/* Inverse of region_name_option (0041885c), from its code: set_region_name of the option's
   text ("region=name": the region among region_names, trailing blanks before '=' and leading
   ones after it dropped; the name's copy its section_names entry, unique); a message from it
   goes to the fatal reporter (no return); the value set_region_name's, so 0.  So the text
   gives the region and its section name back (inv_region_name_option_holds: 1 when the value
   is 0 and the text's region now has the text's name, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *region_names_option[8] __asm__("PTR_DAT_004a2770");
extern char *section_names_option[8] __asm__("DAT_004be5e0");
int inv_region_name_option_holds(const char *region_text, const char *value)
{
  const char *equals = strchr(region_text, '='), *name;
  int length, k;
  if ( value || !equals || !equals[1] )
    return 0;
  for ( length = (int)(equals - region_text); length > 0 && (region_text[length - 1] == ' ' || region_text[length - 1] == '\t'); --length )
    ;
  for ( name = equals + 1; *name == ' ' || *name == '\t'; ++name )
    ;
  for ( k = 0; k < 8; ++k )
    if ( length && !strncmp(region_names_option[k], region_text, (unsigned int)length) && !region_names_option[k][length] )
      return section_names_option[k] && !strcmp(section_names_option[k], name);
  return 0;
}
