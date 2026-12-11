/* Inverse of declare_bit_field (00441270), from its code: a field of a width: the pending
   bits flushed (flush_bit_fields) when the width does not fit the int unit (DAT_004bdb88
   bytes) with them; the header made a bit field (kind nibble 11, flag 0x20 when it has
   0x10; no derivations; a new one-entry table, allocate_derivation_table, not traced;
   index 0; entry 0 {0, 1 | the width at bit 8 | the bits before it at bit 16}
   (set_derivation)); the bits grown by the width; with a name (current_function_name) its
   member symbol (add_member_symbol of the record, the header and the flags), the pending
   list's head when none was pending (the value the list holder, else the member); without
   a name the value the name's byte (0).  A zero width: the int alignment
   (type_alignment), the pending bits flushed, an internal member symbol (class 98, the
   name DAT_004a6898; C++ under a nominal record another: -1) flagged 8 of int type (+0x18
   4, +0x19 0) at offset 0 for a union (mode 6, the value the symbol), else at the count
   aligned (the value the count).  So the state before (pending head, count, bits, kind
   byte) and the trace of those calls are a member when the replay gives the calls and
   the state now (inv_declare_bit_field_member: 1, or 0; -1 unmodelled); each call's
   effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short int_width_bit_field __asm__("DAT_004bdb88");
extern char function_name_bit_field[] __asm__("DAT_004be4e0");
extern char member_name_bit_field[] __asm__("DAT_004a6898");
extern char opt_50_bit_field __asm__("DAT_004be690");
int inv_declare_bit_field_member(unsigned int **pending, const int *count, const unsigned char *bits, int mode, const unsigned int *record, const InvType *header,
                                 int width, unsigned int flags, int value, const InvBitFieldBefore *before, const InvDriverCall *calls, int n)
{
  int at = 0;
  const InvDriverCall *c;
  if ( width )
  {
    int b = (signed char)before->bits, flushed = 0;
    const unsigned int *pending_mid = before->pending;
    unsigned char kind;
    if ( width + b > 8 * int_width_bit_field )
    {
      if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_FLUSH_BITS || c->a != (unsigned int)pending || c->b != (unsigned int)count || c->c != (unsigned int)bits
           || (int)c->d != mode )
        return 0;
      flushed = 1, b = 0, pending_mid = 0;
    }
    kind = (unsigned char)((before->kind & 0xf0) | 0x0b | (before->kind & 0x10 ? 0x20 : 0));
    if ( header->kind_qualifiers != kind || header->derivation_count || header->derivation_index )
      return 0;
    if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_SET_DERIVATION || c->a != (unsigned int)header || c->b || c->c
         || c->d != (((unsigned int)width << 8) | ((unsigned int)b << 16) | 1u) )
      return 0;
    if ( *bits != (unsigned char)(b + width) )
      return 0;
    (void)flushed;
    if ( !function_name_bit_field[0] )
      return at == n && value == 0;
    if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_ADD_MEMBER || c->a != (unsigned int)record || c->b != (unsigned int)header || c->c != flags )
      return 0;
    if ( pending_mid )
      return at == n && *pending == pending_mid && value == (int)pending;
    return at == n && *pending == (unsigned int *)c->value && value == (int)c->value;
  }
  {
    unsigned int alignment, after;
    const unsigned int *symbol;
    if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_TYPE_ALIGNMENT )
      return 0;
    alignment = c->value;
    if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_FLUSH_BITS || c->a != (unsigned int)pending || c->b != (unsigned int)count || c->c != (unsigned int)bits
         || (int)c->d != mode )
      return 0;
    after = c->e;
    if ( opt_50_bit_field )
      return -1;
    if ( at >= n || (c = &calls[at++])->kind != INV_DRIVER_CREATE_SYMBOL || c->b != (unsigned int)member_name_bit_field || c->c != 98 || c->d )
      return 0;
    symbol = (const unsigned int *)c->value;
    if ( !(symbol[2] & 8) || ((const unsigned char *)symbol)[24] != 4 || ((const unsigned char *)symbol)[25] || at != n )
      return 0;
    if ( mode == 6 )
      return symbol[1] == 0 && value == (int)symbol;
    if ( alignment & (alignment - 1) )
      return -1;
    after = (after + alignment - 1) & ~(alignment - 1);
    return (unsigned int)*count == after && symbol[1] == after && value == (int)after;
  }
}
