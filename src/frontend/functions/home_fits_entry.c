#include "compiler_abi.h"
extern long long __cdecl get_ian_asn_entry(int);
extern unsigned int register_masks[24];
extern int __cdecl sizeof_units(SdsTypeHeader *type_header);
int __cdecl home_fits_entry(int symbol, int home, int record, unsigned int *kind_out, int *place_out);

int __cdecl home_fits_entry(int symbol, int home, int record, unsigned int *kind_out, int *place_out)
{
  long long entry;

  if ( *(unsigned char *)(home + 92) == 97 )
    *kind_out = 1;
  else
    *kind_out = 2;
  *place_out = *(unsigned int *)(home + 88);
  if ( *kind_out == 2 && *place_out > 0 )
    return 1;
  entry = get_ian_asn_entry(record);
  if ( *kind_out == 1 )
    return (register_masks[*place_out] & CCM1Q_HIGH_U32(entry)) == 0;
  else
    return sizeof_units((SdsTypeHeader *)(*(unsigned int *)(symbol + 36) + 24)) + *place_out <= (int)entry;
}
