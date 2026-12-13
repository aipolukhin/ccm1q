/* Starts member lookup with an empty base path and a full 32-bit sink for the virtual owner. */
#include "compiler_abi.h"
struct CxxLookupPath;
extern int __cdecl cxx_find_member_in_base_graph(SdsSymbol *, int, SdsSymbol **,
                                         SdsTypeHeader **, int *, char, const struct CxxLookupPath *, unsigned int *);
int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);

int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode)
{
  unsigned int virtual_owner;

  return cxx_find_member_in_base_graph(class_record, 0, member_out, path_out, access_out, lookup_mode, 0, &virtual_owner);
}
