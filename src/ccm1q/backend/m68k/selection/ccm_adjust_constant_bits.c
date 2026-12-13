/* Sign-extend a byte or halfword bit pattern according to the type. */
#include "compiler_abi.h"
extern int __cdecl backend_type_class(unsigned char *constant_word);
extern unsigned int __cdecl class_size_bytes(int);
unsigned int __cdecl ccm_adjust_constant_bits(int constant_word, unsigned char *type_header);

unsigned int __cdecl ccm_adjust_constant_bits(int constant_word, unsigned char *type_header)
{
  int type_class;
  int width_bytes;

  type_class = backend_type_class(type_header);
  width_bytes = class_size_bytes(type_class);
  if ( width_bytes == 1 )
  {
    if ( (constant_word & 0x80u) != 0 )
      return constant_word | 0xFFFFFF00;
  }
  else if ( width_bytes == 2 && (constant_word & 0x8000) != 0 )
  {
    return constant_word | 0xFFFF0000;
  }
  return constant_word;
}
