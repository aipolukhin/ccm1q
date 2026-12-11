/* Inverse of ccm_create_internal_symbol (004291f5), from its code: a symbol from the pool
   (bufd_ptrs: 52 bytes and the name's, or 24 without a name) stored at *out, appended to the
   internal symbols (the tail's link, or the head when there was no tail; the tail then
   it): words +0, +4, +0x0c 0, +0x10 the scope stack's top word, +0x12 0, +0x14 the class
   byte, +0x15 current_storage_class, +8 the flags (0x40 with a name); with a name +0x18,
   +0x19, +0x1a and +0x20 0, then for a hashed nonempty name +0x20 the bucket's head and
   the bucket (identifier_hash) the symbol, and the name at +0x30.  So the symbol after
   gives: the name (or none), the class byte, hashed or not (a4 nonzero, or 0 / any for an
   empty name), the bucket's head before (+0x20), and the tail before: none (the head was
   the symbol: its value before any) or the symbol's predecessor (its link before any) —
   on the head's list, or (*tail_off_list) an internal symbol off it whose link is this
   one (the tail is not always on the head's list).  0 when the symbol is not one the call
   leaves. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *internal_symbol_tail_inverse __asm__("DAT_004bc81c");
extern unsigned int *internal_symbol_head_inverse __asm__("DAT_004bcc28");
extern unsigned short *scope_stack_top_inverse __asm__("DAT_004bcc24");
extern unsigned char current_storage_class_inverse __asm__("DAT_004bdc14");
extern unsigned int *identifier_buckets_inverse[256] __asm__("DAT_004bc820");
extern int __cdecl identifier_hash_inverse(const char *name) __asm__("FUN_0047b5b9");

int inv_ccm_create_internal_symbol(const unsigned int *const *out, InvInternalSymbol *before)
{
  const unsigned char *symbol = (const unsigned char *)*out;
  const unsigned int *words = (const unsigned int *)symbol, *link;
  memset(before, 0, sizeof(*before));
  if ( !symbol || internal_symbol_tail_inverse != words || words[0] || words[1] || words[3] || *(const unsigned short *)(symbol + 18)
       || *(const unsigned short *)(symbol + 16) != *scope_stack_top_inverse || symbol[21] != current_storage_class_inverse )
    return 0;
  before->symbol_class = symbol[20];
  if ( words[2] == 64 )
  {
    const char *name = (const char *)symbol + 48;
    int hash;
    if ( symbol[24] || symbol[25] || *(const unsigned short *)(symbol + 26) )
      return 0;
    before->name = name;
    if ( *name && identifier_buckets_inverse[hash = identifier_hash_inverse(name)] == words )
      before->hashed = 1, before->bucket = hash, before->bucket_head = words[8];
    else if ( words[8] )
      return 0;
    else
      before->hashed = *name ? 0 : -1;   /* (-1: an empty name, a4 any) */
  }
  else if ( words[2] )
    return 0;
  /* the tail before: none when the head is the symbol, else its predecessor */
  if ( internal_symbol_head_inverse == words )
    before->tail_none = 1;
  for ( link = internal_symbol_head_inverse; link && link != words; link = (const unsigned int *)*link )
    if ( *link == (unsigned int)words )
    {
      before->predecessor = link;
      break;
    }
  if ( !before->tail_none && !before->predecessor )
    before->tail_off_list = 1;
  return 1;
}
