/* 0043254f discard_lookahead_symbols (READ: IDA. Unlinks newer symbols from the hash, frees their symbol-pool storage and reestablishes the saved tail.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern int __cdecl unlink_internal_symbol_from_hash(SdsNominalRecordCandidate *) __asm__("FUN_0042ffa2");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern char *symbol_pool __asm__("DAT_004a2b24");
SdsNominalRecordCandidate *__cdecl discard_lookahead_symbols(SdsNominalRecordCandidate *saved_tail) __asm__("FUN_0043254f");

SdsNominalRecordCandidate *__cdecl discard_lookahead_symbols(SdsNominalRecordCandidate *saved_tail)
{
  internal_symbol_tail = saved_tail;
  for ( SdsNominalRecordCandidate *symbol = saved_tail->next; symbol; symbol = symbol->next )
    unlink_internal_symbol_from_hash(symbol);
  vfree(symbol_pool, (unsigned int)internal_symbol_tail->next);
  SdsNominalRecordCandidate *tail = internal_symbol_tail;
  tail->next = nullptr;
  return tail;
}
