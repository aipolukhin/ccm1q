/* Inverse of type_fits_register (00407c27), from its code: backend_select_result_rule of
   the header's type class with no non-register path.  So the value gives the classes
   (inv_backend_select_result_rule) and the headers of them; inv_type_fits_register_holds
   reads one header. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl backend_type_class_fits(const void *header) __asm__("FUN_00486135");
extern void *__cdecl backend_select_result_rule_fits(int type_class, int *requires_nonregister_path) __asm__("FUN_0047054a");

int inv_type_fits_register_holds(const void *header, int value)
{
  int requires = 0;
  backend_select_result_rule_fits(backend_type_class_fits(header), &requires);
  return (requires == 0) == (value != 0);
}
