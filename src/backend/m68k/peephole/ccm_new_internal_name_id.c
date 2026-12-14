/* Return the next internal name ID and diagnose counter wraparound. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern int internal_label_counter;
extern char str_gnext[];
int ccm_new_internal_name_id(void)
{
  int id;

  id = internal_label_counter++;
  if ( !internal_label_counter )
    report_internal_error(str_gnext);
  return id;
}
