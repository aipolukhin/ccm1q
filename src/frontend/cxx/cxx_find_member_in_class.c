/* Start member lookup at the named class. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

int cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsSymbol **path_out, int *access_out, char lookup_mode)
{
  SdsSymbol *virtual_owner;

  return cxx_find_member_in_base_graph(class_record, 0, member_out, path_out, access_out, lookup_mode, 0, &virtual_owner);
}
