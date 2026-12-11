/* Inverse of put_export_line (00454c5e), from its code: the export directive's text
   (PTR_s_EXPORT_004ae7c0) and put_label_line of the name.  So a text gives the name
   (inv_put_label_line), its length, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char *export_directive_inverse __asm__("PTR_s_EXPORT_004ae7c0");

int inv_put_export_line(const char *text, char *name)
{
  unsigned int n = (unsigned int)strlen(export_directive_inverse);
  if ( strncmp(text, export_directive_inverse, n) )
    return -1;
  return inv_put_label_line(text + n, name);
}
