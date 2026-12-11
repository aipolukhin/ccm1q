/* Inverse of clear_qualifiers (0042fe77), from its code: past the array derivations (kind
   3) it stops at the first other kind; kind 0 (none, or a stored 0): the qualifier bits
   cleared in the header's kind; kind 2 (a function): nothing; another kind v: the header
   given its own table (copy_type_derivations: its index 0 when it was positive, the
   entries from it on) and set_derivation of that depth with v & ~kind_mask and payload 0
   (kind 0x10 instead reads 004857fe, a trap stub: not modelled).  So for the header after
   (the ways, bits):
   1  the kind's qualifier bits any (*free_bits, the low byte of the mask);
   2  unchanged;
   4  at one of indices[] (the depths whose kind k after has k & kind_mask == 0, the
      depths before it all arrays, its entry's payload 0 unless it is the inline first
      one, the header's index not positive, and some v = k | s, s within the mask, not 0,
      2 or 3 and without 0x10 there): that kind any such v (its payload lost), and the
      header's index: 0 or any positive (the table's address lost), or -v inline;
   8  the inline first derivation v (within the mask: v & ~mask == 0) cleared to index 0:
      the header's table from the derivation at depth 1 on;
   16 a kind with 0x10 there or in the mask (004857fe's payload, a trap stub): not
      modelled. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl derivation_kind_at_clear(InvType *header, int depth) __asm__("FUN_0048572d");

typedef struct { int kind, payload; } DerivationEntry;

static int some_kind(unsigned int kept, unsigned int kind_mask)
{
  /* the kinds kept | s, s within the mask without 0x10: 2^bits of them; of them 0, 2 and 3
     refused (each one when its bits outside the mask are the kept ones) */
  static const unsigned int refused[3] = {0, 2, 3};
  unsigned int free = kind_mask & ~0x10u, bits = (unsigned int)__builtin_popcount(free);
  int k, excluded = 0;
  if ( kept & 0x10 )
    return 0;
  for ( k = 0; k < 3; ++k )
    excluded += (refused[k] & ~free) == kept;
  return (1 << (bits < 2 ? bits : 2)) > excluded;
}

static int payload_zero(const InvType *header, int depth)
{
  const DerivationEntry *table = (const DerivationEntry *)header->derivation_table;
  if ( header->derivation_index < 0 )
    return !depth || !table[depth - 1].payload;
  return !table[depth + header->derivation_index].payload;
}

int inv_clear_qualifiers(InvType *header, unsigned int qualifier_mask, unsigned int kind_mask, int *indices, int *index_count, unsigned int *free_bits)
{
  int depth, kind, ways = 0;
  *index_count = 0, *free_bits = 0;
  for ( depth = 0; ; ++depth )
  {
    kind = derivation_kind_at_clear(header, depth);
    if ( depth < header->derivation_count && header->derivation_index <= 0 && !((unsigned int)kind & kind_mask) )
    {
      if ( (kind & 0x10) || (kind_mask & 0x10) )
        ways |= 16;
      if ( !(kind & 0x10) && some_kind((unsigned int)kind, kind_mask) && payload_zero(header, depth) )
        indices[(*index_count)++] = depth, ways |= 4;
    }
    if ( kind != 3 )
      break;
  }
  if ( !kind && !(header->kind_qualifiers & qualifier_mask & 0xff) )
    *free_bits = qualifier_mask & 0xff, ways |= 1;
  if ( kind == 2 )
    ways |= 2;
  if ( !header->derivation_index && header->derivation_count && some_kind(0, kind_mask & ~0x10u) )
    ways |= 8;
  return ways;
}
