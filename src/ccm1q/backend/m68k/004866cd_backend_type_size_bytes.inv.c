/* Inverse of backend_type_size_bytes (004866cd), from its code: sizeof_units, 1 (and a
   "zero sized object" message) for 0.  So a size n gives sizeof_units n, and 1 also 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

/* The size without the code's diagnostics (for the inverses' own questions about a type: a report would count an error,
   report_diagnostic 00490f2c, error_count, and fill diagnostic_message): sizeof_units 0048656a, except where that
   path reports: a function (derivation kind 2: 0 units, "invalid zero sized object" here) and a structure not completely
   defined (no derivation, a tag kind: complete_struct_descriptor 004864ef's "not completely defined" when its
   descriptor's size is 0).  _units: the units, 0 for those (and any zero size); _quiet: backend_type_size_bytes's own
   value, 1 for a zero size as the code returns after its message.  O(1) */
extern int __cdecl ccm_derivation_kind_size(const InvType *type) __asm__("FUN_004856d0");
extern void *__cdecl struct_descriptor_size(const InvType *type) __asm__("FUN_00486495");
extern int __cdecl sizeof_units_size(const InvType *type) __asm__("FUN_0048656a");
extern short ccm_type_widths_size[] __asm__("DAT_004bdb80");
int inv_backend_type_size_bytes_units(const InvType *type)
{
  int derivation = ccm_derivation_kind_size(type), code = type->kind_qualifiers & 15;
  if ( derivation == 2 )
    return 0;
  if ( !derivation && ccm_type_widths_size[code] < 0 && code != 11 && !((const int *)struct_descriptor_size(type))[1] )
    return 0;
  return sizeof_units_size(type);
}
int inv_backend_type_size_bytes_quiet(const InvType *type)
{
  int units = inv_backend_type_size_bytes_units(type);
  return units ? units : 1;
}

void inv_backend_type_size_bytes(int size, InvValueSet *units)
{
  units->except = 0, units->count = 0;
  if ( size == 1 )
    units->value[units->count++] = 0;
  if ( size )
    units->value[units->count++] = size;
}
