/* Inverse of name_in_list (00454833), from its code: 0 when the list is not kept
   (DAT_004a7b78); else along the named records (DAT_004b8688, by +0x20) 1 at one whose
   name (+0x30) equals the name, 0 at the end.  So the value gives the names among the
   list's (1) or the rest (0) (inv_name_in_list_holds reads one). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char name_list_kept_in __asm__("DAT_004a7b78");
extern const unsigned char *name_list_head_in __asm__("DAT_004b8688");
int inv_name_in_list_holds(const char *name, int value)
{
  const unsigned char *record;
  int found = 0;
  if ( name_list_kept_in )
    for ( record = name_list_head_in; record && !found; record = *(const unsigned char *const *)(record + 32) )
      found = !strcmp((const char *)record + 48, name);
  return found == (value != 0);
}
