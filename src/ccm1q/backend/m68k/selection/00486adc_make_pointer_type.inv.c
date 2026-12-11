/* Inverse of make_pointer_type (00486adc), from its code: the destination has the
   source's kind, one derivation more, and either (no derivations nor entries, or index 0)
   the source's table with index -4, or a new table: entry 0 the pointer {4, 0}, then for an
   inline source index entry 1 {-index, 0} and its entries from 2, else its entries from
   its index on, from 1 (derivation_entry_count of them).  So the source has the
   destination's kind and one derivation less, and: the shared table (index 0, or any
   index without derivations for a kind that is no aggregate: *index_any), or an inline
   index (-kind of entry 1) and the entries from 2, or a table whose entries from its
   index are the destination's from 1 (the table's address and the index lost: its
   entries given; an entry 1 {k > 0, 0} reads both ways: *both).  0 when the destination is
   none of those (its own table probed first: a header that is no image may have none).
   inv_make_pointer_type_source_holds: whether a header is one of the source's. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_make_pointer_type(const InvType *destination, InvPointerTypeSource *source)
{
  const int *entries = (const int *)destination->derivation_table;
  int kind = destination->kind_qualifiers & 15, aggregate = kind >= 9 && kind <= 12;
  memset(source, 0, sizeof(*source));
  source->kind_qualifiers = destination->kind_qualifiers;
  source->derivation_count = (unsigned char)(destination->derivation_count - 1);
  if ( destination->derivation_index == -4 )
  {
    source->form = 0, source->table = destination->derivation_table;
    source->index_any = !source->derivation_count && !aggregate;   /* (else index 0) */
    return 1;
  }
  if ( destination->derivation_index != 0 || !inv_decay_operand_readable(entries, 8) || entries[0] != 4 || entries[1] != 0 )
    return 0;
  source->destination_entries = entries;
  if ( source->derivation_count && inv_decay_operand_readable(entries, 16) && entries[2] > 0 && entries[3] == 0 )
  {
    /* an inline index: entry 1 its kind, the entries after */
    source->form = 1, source->index = (short)-entries[2], source->both = 1;
    source->entries = source->derivation_count - 1 + aggregate, source->first = entries + 4;
  }
  else
  {
    source->form = 2;
    source->entries = source->derivation_count + aggregate, source->first = entries + 2;
  }
  return 1;
}

int inv_make_pointer_type_source_holds(const InvPointerTypeSource *source, const InvType *header)
{
  int kind = header->kind_qualifiers & 15, aggregate = kind >= 9 && kind <= 12, entries;
  if ( header->kind_qualifiers != source->kind_qualifiers || header->derivation_count != source->derivation_count )
    return 0;
  if ( source->form == 0 )
    return header->derivation_table == source->table && (!header->derivation_index || source->index_any);
  entries = header->derivation_count + aggregate;
  /* the inline reading: its kind entry 1, its table's entries from 2 */
  if ( source->form == 1 && header->derivation_count && header->derivation_index == source->index
       && !memcmp(header->derivation_table, source->first, 8u * (unsigned int)source->entries) )
    return 1;
  /* the table reading: the entries from its index those from 1 */
  if ( (source->form == 2 || source->both) && header->derivation_index && (header->derivation_count || entries)
       && !(header->derivation_count && header->derivation_index < 0) )
    return !memcmp((const int *)header->derivation_table + 2 * header->derivation_index, source->destination_entries + 2, 8u * (unsigned int)entries);
  return 0;
}
