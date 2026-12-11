/* Inverse of make_temporary (00455624), from its code: a bit field's type becomes its kind
   code (bit_field_kind_code) with no derivations (the rest of that header the stack's);
   mkinter of the type, make_variable_node of the temporary, make_indirection of that.
   So a result gives: make_indirection's INDIRECT (inv_make_indirection_node way 1) over a
   VARIABLE (inv_make_variable_node: the temporary) of a temporary (inv_mkinter: its type
   before, *before); the type given: (1) that type when it is no bit field
   (header_is_bit_field), or (2) a bit field whose kind code is the type's kind byte (the
   0xc0 bits any: clear_qualifiers) — inv_bit_field_kind_code of it.  The ways, 0 when the
   result is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_bit_field_temporary(const void *header) __asm__("FUN_00485acf");

int inv_make_temporary(const InvNode *result, InvMkinter *before, unsigned int *entry)
{
  unsigned int variable;
  InvPointerTypeSource source;
  int ways = 0;
  if ( !(inv_make_indirection_node(result, &variable) & 1) || !inv_make_variable_node((const InvNode *)variable, entry, &source)
       || !inv_mkinter((unsigned int *)*entry, before) )
    return 0;
  /* (bit-field-ness reads the kind's low nibble and the derivations: clear_qualifiers keeps them) */
  if ( before->type_ways && !header_is_bit_field_temporary(&before->type) )
    ways |= 1;
  if ( (before->type_ways & 1) && !before->type.derivation_count )
    ways |= 2;   /* (a bit field whose code is the kind byte, any of its 0xc0 bits: inv_bit_field_kind_code) */
  return ways;
}
