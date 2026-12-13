/* Finds a unique base of the source aggregate and checks access to that base. */
#include "compiler_abi.h"
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern SdsSymbol *__cdecl cxx_resolve_accessible_base_path(int, SdsSymbol *, int *, int *);
extern int __cdecl cxx_base_is_inaccessible(SdsSymbol *, SdsSymbol *, int);
int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type);

int __cdecl pointer_targets_compatible(SdsTypeHeader *derived_type, SdsTypeHeader *base_type)
{
  SdsSymbol *derived_class = (SdsSymbol *)struct_descriptor(derived_type);
  SdsTypeDescriptor *requested_base = struct_descriptor(base_type);
  int ambiguous;
  int access;
  SdsSymbol *base_entry = cxx_resolve_accessible_base_path((int)requested_base, derived_class, &ambiguous, &access);
  return base_entry && !ambiguous && (!access || !cxx_base_is_inaccessible(derived_class, base_entry, 0));
}
