/* 0044cd96 queue_cxx_static_initializer (READ: IDA. Marks a pending static initializer and appends it to the local or module queue based on its symbol scope.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_static_objects __asm__("DAT_004bd6a4");
extern SdsNameListBlock *cxx_static_initializers __asm__("DAT_004bc474");
__int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol) __asm__("FUN_0044cd96");

__int16 __cdecl queue_cxx_static_initializer(SdsNominalRecordCandidate *symbol)
{
  unsigned int flags = symbol->flags_08 & ~0xbb00u;
  if ( (flags & 0xff00u) != 0x4000u )
    return (short)flags;

  symbol->flags_08 |= 0x400u;
  SdsNameListBlock **head = cxx_symbol_scope_id(symbol)
    ? &cxx_static_objects : &cxx_static_initializers;
  return (short)(unsigned int)append_symbol_to_block_list(symbol, head);
}
