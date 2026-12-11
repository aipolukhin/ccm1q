/* 0043bf84 cxx_unqueue_temporary_destructor (READ: IDA. Removes a temporary from the expression cleanup list and clears the companion flag. Its only caller overwrites EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern SdsNameListBlock *cxx_expression_destructor_records __asm__("DAT_004bd6d8");
extern SdsNominalRecordCandidate *__cdecl cxx_find_temporary_companion(const SdsNominalRecordCandidate *) __asm__("FUN_0043cee3");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_uncltmp[] __asm__("s_uncltmp_004a6574");
void __cdecl cxx_unqueue_temporary_destructor(SdsNominalRecordCandidate *temporary) __asm__("FUN_0043bf84");

void __cdecl cxx_unqueue_temporary_destructor(SdsNominalRecordCandidate *temporary)
{
  temporary->flags_08 &= ~0x402u;
  if ( !cxx_type_needs_destruction(&temporary->type_header_18) )
    return;
  for ( SdsNameListBlock *block = cxx_expression_destructor_records; block; block = block->next )
  {
    for ( int index = block->count - 1; index >= 0; --index )
    {
      if ( block->records[index] != temporary )
        continue;
      block->records[index] = nullptr;
      SdsNominalRecordCandidate *companion = cxx_find_temporary_companion(temporary);
      if ( companion )
        companion->flags_08 &= ~2u;
      --cxx_temporaries_pending;
      return;
    }
  }
  ccm_template_error(str_uncltmp);
}
