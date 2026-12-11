/* Inverse of add_type_qualifier (00485e81), from its code: the header's derivation kinds
   from 0 (derivation_kind_at) past the arrays (3): none (0) the qualifier or-ed into the
   kind byte, the value the header; a function (2) nothing, the value 2; another (a
   pointer) the header's derivations made its own (copy_type_derivations from a copy of
   it, copy_words8) and that entry's kind or-ed with the flag (set_derivation, payload 0;
   a kind with 0x10: 004857fe for the payload, a trap stub here: -1), the value
   set_derivation's.  So the header before (its 8 bytes) and the trace of those calls are
   a member when the calls are the walk's and the header now the rule's (the kind byte's
   qualifier bits before any: a family); the calls' effects are their inverses'
   (inv_add_type_qualifier_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_add_type_qualifier_member(const InvType *header, char qualifier, int flag, int value, const InvType *before, const InvDriverCall *calls, int count)
{
  int at = 0, index = 0, kind;
  for ( ;; )
  {
    if ( at >= count || calls[at].kind != INV_DRIVER_DERIVATION_KIND || calls[at].a != (unsigned int)header || (int)calls[at].b != index )
      return 0;
    kind = (int)calls[at++].value;
    if ( !kind )
      return at == count && value == (int)header && header->kind_qualifiers == (unsigned char)(before->kind_qualifiers | qualifier)
             && header->derivation_count == before->derivation_count && header->derivation_index == before->derivation_index
             && header->derivation_table == before->derivation_table;
    if ( kind == 2 )
      return at == count && value == 2 && !memcmp(header, before, sizeof(*before));
    if ( kind != 3 )
      break;
    ++index;
  }
  if ( kind & 0x10 )
    return -1;
  if ( at + 2 != count || calls[at].kind != INV_DRIVER_COPY_DERIVATIONS || calls[at].b != (unsigned int)header || calls[at].c != 0 )
    return 0;
  ++at;
  return calls[at].kind == INV_DRIVER_SET_DERIVATION && calls[at].a == (unsigned int)header && (int)calls[at].b == index && (int)calls[at].c == (kind | flag)
         && calls[at].d == 0 && (int)calls[at].value == value;
}
