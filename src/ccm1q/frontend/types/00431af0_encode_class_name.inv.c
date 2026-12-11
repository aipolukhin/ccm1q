/* Inverse of encode_class_name (00431af0), from its code: a negative position is -1; no
   symbol writes an empty name (a 0); a symbol's scope record (the member records after it,
   next_member_record, up to the class 121 / 117 / 119 one for a class 120 / 116 / other
   symbol) of a type other than 121's names the enclosing class first (its descriptor,
   ccm_function_descriptor, encoded the same way, its end's 0 and the next byte "::"), then
   the symbol's name (+0x30, +0x31 with +0x0b bit 1) and its 0 when they fit the size; the
   value the position past it, -1 when it does not fit.  So the written bytes and the value
   are a member when the walk (forward accessors) gives them (inv_encode_class_name_holds:
   1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int **__cdecl next_member_record_encode(unsigned int **cursor, unsigned int **start) __asm__("FUN_00486f3a");
extern unsigned int __cdecl function_descriptor_encode(const void *type) __asm__("FUN_004857aa");
static int expected(const unsigned char *symbol, char *want, int at, int size, int depth)
{
  const unsigned char *name;
  int n;
  if ( at < 0 || depth > 64 )
    return -1;
  if ( symbol )
  {
    unsigned int *cursor = (unsigned int *)symbol;
    int scope = symbol[20] == 120 ? 121 : symbol[20] == 116 ? 117 : 119;
    do
      next_member_record_encode(&cursor, &cursor);
    while ( cursor && ((const unsigned char *)cursor)[20] != scope );
    if ( scope != 121 && cursor && ((const unsigned char *)cursor)[24] )
    {
      int end = expected((const unsigned char *)function_descriptor_encode((const unsigned char *)cursor + 24), want, at, size, depth + 1);
      if ( end < 0 || end + 1 > size )
        return -1;
      want[end - 1] = ':', want[end] = ':', at = end + 1;
    }
    name = symbol + (symbol[11] & 1 ? 49 : 48), n = (int)strlen((const char *)name) + 1;
    if ( at + n > size )
      return -1;
    memcpy(want + at, name, (unsigned int)n);
    return at + n;
  }
  if ( at + 1 > size )
    return -1;
  want[at] = 0;
  return at + 1;
}
int inv_encode_class_name_holds(const unsigned char *symbol, const char *buffer, int at, int size, int value)
{
  static char want[4096];
  int end;
  if ( size > (int)sizeof(want) )
    return -1;
  memset(want, 0, sizeof(want));
  end = expected(symbol, want, at, size, 0);
  return end == value && (end < 0 || !memcmp(want + at, buffer + at, (unsigned int)(end - at)));
}
