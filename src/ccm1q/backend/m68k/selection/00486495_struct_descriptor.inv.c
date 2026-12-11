/* Inverse of struct_descriptor (00486495), from its code: the header's descriptor (the
   payload of its derivation entry), or, when that has size 0 and an alias type, the alias
   type's descriptor.  So for the header and a result: bit 0, its own descriptor; bit 1,
   its descriptor's alias's (the ways). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int __cdecl function_descriptor_struct(InvType *header) __asm__("FUN_004857aa");

int inv_struct_descriptor(InvType *header, const void *result)
{
  unsigned char *own = (unsigned char *)function_descriptor_struct(header);
  int ways = 0;
  if ( !*(unsigned int *)(own + 4) && own[0x18] )
    ways |= (const void *)function_descriptor_struct((InvType *)(own + 0x18)) == result ? 2 : 0;
  else
    ways |= own == result ? 1 : 0;
  return ways;
}
