/* 004058a7. Return the next internal name ID and diagnose counter wraparound. */
#include "ccm1q_raw.h"
extern int internal_label_counter __asm__("DAT_004b70b0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_gnext[] __asm__("s_gnext_004a169c");
int ccm_new_internal_name_id() __asm__("FUN_004058a7");

int ccm_new_internal_name_id()
{
  int id; // [esp+Ch] [ebp-4h]

  id = internal_label_counter++;
  if ( !internal_label_counter )
    ccm_template_error(str_gnext);
  return id;
}
