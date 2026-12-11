/* 0042ff5d cxx_insert_symbol_at_scope (READ: IDA. Prepends the record to its name hash bucket and assigns the 16-bit class scope number.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern SdsNominalRecordCandidate *identifier_buckets[256] __asm__("DAT_004bc820");
extern int __cdecl identifier_hash(const char *identifier) __asm__("FUN_0047b5b9");
__int16 __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *symbol, short insertion_scope) __asm__("FUN_0042ff5d");

__int16 __cdecl cxx_insert_symbol_at_scope(SdsNominalRecordCandidate *symbol, short insertion_scope)
{
  SdsNominalRecordCandidate **bucket;

  bucket = &identifier_buckets[identifier_hash(symbol->name_prefix_30)];
  *cxx_symbol_hash_next_slot(symbol) = *bucket;
  *bucket = symbol;
  cxx_set_symbol_scope_id(symbol, insertion_scope);
  return insertion_scope;
}
