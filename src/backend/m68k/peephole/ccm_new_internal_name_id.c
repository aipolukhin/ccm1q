/* Return the next internal name ID and diagnose counter wraparound. */
#include "compiler_abi.h"
extern int internal_label_counter;
extern int __cdecl ccm_template_error(char *Source);
extern char str_gnext[];
int ccm_new_internal_name_id();

int ccm_new_internal_name_id()
{
  int id;

  id = internal_label_counter++;
  if ( !internal_label_counter )
    ccm_template_error(str_gnext);
  return id;
}
