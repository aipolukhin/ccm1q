/* 0043be14 cxx_make_object_temporary (READ: IDA. Creates an object temporary and queues destruction when required, with a companion record for a nested expression.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl mkinter(const SdsTypeHeaderCandidate *source_header) __asm__("FUN_00455682");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *) __asm__("FUN_0043a8b0");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern int current_block_scope __asm__("DAT_004be878");
extern int cxx_nested_expression_depth __asm__("DAT_004bd6e8");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *, SdsNameListBlock **) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_expression_destructor_records __asm__("DAT_004bd6d8");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *object_type) __asm__("FUN_0043be14");

SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *object_type)
{
  SdsNominalRecordCandidate *temporary = (SdsNominalRecordCandidate *)mkinter(object_type);
  temporary->flags_08 |= 0x400;
  if ( !cxx_type_needs_destruction(object_type) )
    return temporary;
  if ( cxx_nested_expression_depth )
  {
    SdsNominalRecordCandidate *companion;
    ccm_create_internal_symbol((_DWORD *)&companion, temporary->name_prefix_30, 96, 0);
    companion->flags_08 = 0x10a;
    companion->flags_08 |= temporary->flags_08 & 0x400400;
    copy_words8((unsigned int *)&companion->type_header_18, (const unsigned int *)&shift_count_type);
    companion->declaration_block_scope_2c = current_block_scope;
  }
  append_symbol_to_block_list(temporary, &cxx_expression_destructor_records);
  ++cxx_temporaries_pending;
  return temporary;
}
