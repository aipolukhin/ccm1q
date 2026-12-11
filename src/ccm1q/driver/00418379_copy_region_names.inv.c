/* Inverse of copy_region_names (00418379), from its code: the region names (PTR_DAT_004a2770)
   copied into the section names (DAT_004be5e0) slot by slot through the closing none; the
   value that slot.  So the section names before (through it) are lost (any); now the
   region names, the value the closing slot (inv_copy_region_names_holds: 1 when so, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *region_names_copy[] __asm__("PTR_DAT_004a2770");
extern char *section_names_copy[] __asm__("DAT_004be5e0");
int inv_copy_region_names_holds(char **value)
{
  int k;
  for ( k = 0; region_names_copy[k]; ++k )
    if ( section_names_copy[k] != region_names_copy[k] )
      return 0;
  return !section_names_copy[k] && value == &section_names_copy[k];
}
