/* 00461965 note_variable_use (READ: a source variable's use on the current handle: VAR node, owner under flag 4, access kind and pair, note_use_related) */
#include "ccm1q_raw.h"
extern void *current_use_context __asm__("DAT_004b8790");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsSourceScopeOwnerCandidate *__cdecl ccm_get_expression_owner(SdsNodeCandidate *expression, signed __int8 flags, void *source_record) __asm__("FUN_00462843");
extern char __cdecl alias_access_kind(int, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00462c01");
extern void __cdecl set_owner_access(int, char, _DWORD *, SdsNodeCandidate *expression, _DWORD *) __asm__("FUN_00462b5d");
extern _DWORD ccm1q_ref_004a4b70[42] __asm__("DAT_004a4b70");
extern void __cdecl note_use_related(SdsNodeCandidate *expression, SdsSourceScopeOwnerCandidate *owner_or_null, unsigned int mode) __asm__("FUN_004619e7");
void __cdecl note_variable_use(void *current_context, void *source_record) __asm__("FUN_00461965");

void __cdecl note_variable_use(void *current_context, void *source_record)
{
  SdsSourceScopeOwnerCandidate *owner_or_null; // [esp+Ch] [ebp-Ch]
  SdsNodeCandidate *expression; // [esp+10h] [ebp-8h]
  char access_kind; // [esp+14h] [ebp-4h]

  current_use_context = current_context;
  expression = make_variable_node((int)source_record);
  owner_or_null = ccm_get_expression_owner(expression, 4, source_record);
  access_kind = alias_access_kind((int)source_record, (SdsTypeHeaderCandidate *)source_record + 3);
  set_owner_access((int)owner_or_null, access_kind, &ccm1q_ref_004a4b70[2 * access_kind], nullptr, nullptr);
  note_use_related(expression, owner_or_null, 0);
}
