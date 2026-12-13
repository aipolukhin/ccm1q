#include "compiler_abi.h"
extern int __cdecl set_ian_asn(int, int, int);
extern unsigned int register_masks[24];
int __cdecl set_ian_asn_by_kind(int statement_address, int location_kind, int location_index);

int __cdecl set_ian_asn_by_kind(int statement_address, int location_kind, int location_index)
{
  if ( location_kind == 1 )
    return set_ian_asn(statement_address, 0, register_masks[location_index]);
  else
    return set_ian_asn(statement_address, location_index, 0);
}
