#include "compiler_abi.h"
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern unsigned int __cdecl set_derivation_at(int, unsigned int, unsigned int, int);
int __cdecl make_tagged_type(int type_address, int tag_address);

int __cdecl make_tagged_type(int type_address, int tag_address)
{
  int record_class;

  record_class = *(char *)(tag_address + 20);
  switch ( record_class )
  {
    case 't':
      *(unsigned char *)type_address = 10;
      break;
    case 'v':
      *(unsigned char *)type_address = 12;
      break;
    case 'x':
      *(unsigned char *)type_address = 9;
      break;
  }
  *(unsigned char *)(type_address + 1) = 0;
  allocate_derivation_table((unsigned int *)(type_address + 4), 1);
  *(unsigned short *)(type_address + 2) = 0;
  return set_derivation_at(type_address, 0, 0, tag_address);
}
