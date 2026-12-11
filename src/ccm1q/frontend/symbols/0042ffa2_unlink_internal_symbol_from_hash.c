/* 0042ffa2 unlink_internal_symbol_from_hash (READ: IDA. Unlinks a named internal symbol from its identifier hash bucket. The hash chain is stored at offset 0x20.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern int __cdecl identifier_hash(const char *identifier) __asm__("FUN_0047b5b9");
extern SdsNominalRecordCandidate *identifier_buckets[256] __asm__("DAT_004bc820");
int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *symbol) __asm__("FUN_0042ffa2");

int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *symbol)
{
  if ( !(symbol->flags_08 & 0x40) )
    return (int)symbol;
  if ( !symbol->name_prefix_30[0] )
    return 0;

  const int bucket = identifier_hash(symbol->name_prefix_30);
  SdsNominalRecordCandidate **link = &identifier_buckets[bucket];
  while ( *link )
  {
    SdsNominalRecordCandidate *current = *link;
    SdsNominalRecordCandidate **next_link = cxx_symbol_hash_next_slot(current);
    if ( current == symbol )
    {
      *link = *next_link;
      return (int)*link;
    }
    link = next_link;
  }
  return 0;
}
