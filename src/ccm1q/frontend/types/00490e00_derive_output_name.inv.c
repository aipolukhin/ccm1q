/* Inverse of derive_output_name (00490e00), from its code: the input's base name (the part
   after its last '/', then '\\', then ':') up to its last '.' (its end without one) and the
   suffix in derived_output_name; the value that name when it differs from the base name
   (paths_differ), else 0.  So the name gives the base name's stem and the suffix back (the
   stem's suffix lost: any) (inv_derive_output_name_holds: 1 when the buffer and the value are
   the input's and the suffix's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char derived_output_name_inv[52] __asm__("DAT_004b5880");
static const char *base_of(const char *name)
{
  const char *p;
  if ( (p = strrchr(name, '/')) )
    name = p + 1;
  if ( (p = strrchr(name, '\\')) )
    name = p + 1;
  if ( (p = strrchr(name, ':')) )
    name = p + 1;
  return name;
}
int inv_derive_output_name_holds(const char *input_name, const char *suffix, const char *value)
{
  const char *base = base_of(input_name), *dot = strrchr(base, '.');
  int stem = dot ? (int)(dot - base) : (int)strlen(base), made = (int)strlen(derived_output_name_inv);
  if ( made != stem + (int)strlen(suffix) || strncmp(derived_output_name_inv, base, (unsigned int)stem) || strcmp(derived_output_name_inv + stem, suffix) )
    return 0;
  return value == (inv_paths_differ_holds(base, derived_output_name_inv, 1) ? derived_output_name_inv : 0);
}
