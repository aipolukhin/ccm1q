/* 0047a241 make_chunk_iterator (READ: an iterator (index, chunk, relative, owner) at an index of the owner's chunk list (+0x2c; the template error chmake past it)) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_chmake[] __asm__("s_chmake_004ae470");
unsigned int *__cdecl make_chunk_iterator(unsigned int *iterator, unsigned int owner, unsigned int index) __asm__("FUN_0047a241");

unsigned int *__cdecl make_chunk_iterator(unsigned int *iterator, unsigned int owner, unsigned int index)
{
  unsigned int whole_index; // [esp+Ch] [ebp-10h]
  _DWORD *i; // [esp+10h] [ebp-Ch]

  whole_index = index;
  for ( i = *(_DWORD **)(owner + 44); i && i[1] <= index; i = (_DWORD *)*i )
    index -= i[1];
  if ( !i )
    ccm_template_error(str_chmake);
  *iterator = whole_index;
  iterator[1] = (unsigned int)i;
  iterator[2] = index;
  iterator[3] = owner;
  return iterator;
}
