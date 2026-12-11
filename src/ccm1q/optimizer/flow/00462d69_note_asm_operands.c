/* 00462d69 note_asm_operands (READ: an asm statement's operands (string bad ASMT type): the handle's uses cleared, each kind-2 symbol marked and its owner's uses noted) */
#include "ccm1q_raw.h"
extern void *current_use_context __asm__("DAT_004b8790");
extern int __cdecl clear_use_list(int) __asm__("FUN_00461c24");
extern SdsSourceScopeOwnerCandidate *__cdecl variable_owner(signed __int8 flags, _DWORD *source_record) __asm__("FUN_00462e88");
extern char __cdecl alias_access_kind(int, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00462c01");
extern void __cdecl set_owner_access(int, char, _DWORD *, SdsNodeCandidate *expression, _DWORD *) __asm__("FUN_00462b5d");
extern _DWORD ccm1q_ref_004a4b70[42] __asm__("DAT_004a4b70");
extern void __cdecl note_use_routing(SdsNodeCandidate *expression_or_null, void *owner_identity, int a3) __asm__("FUN_004624bb");
extern void __cdecl note_use_related(SdsNodeCandidate *expression, SdsSourceScopeOwnerCandidate *owner_or_null, unsigned int mode) __asm__("FUN_004619e7");
extern void __cdecl note_use_multiplicity(SdsNodeCandidate *expression_or_null, void *owner_identity, int) __asm__("FUN_00462618");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bad_asmt_type[] __asm__("s_bad_ASMT_type_004a8738");
int *__cdecl note_asm_operands(void *asm_context, int *operand_list) __asm__("FUN_00462d69");

int *__cdecl note_asm_operands(void *asm_context, int *operand_list)
{
  int *result; // eax
  int operand_kind; // [esp+Ch] [ebp-14h]
  SdsSourceScopeOwnerCandidate *owner_or_null; // [esp+10h] [ebp-10h]
  char access_kind; // [esp+14h] [ebp-Ch]
  int operand_symbol; // [esp+18h] [ebp-8h]
  int *operand; // [esp+1Ch] [ebp-4h]

  current_use_context = asm_context;
  clear_use_list((int)asm_context);
  result = operand_list;
  for ( operand = operand_list; operand; operand = (int *)*operand )
  {
    operand_kind = *((char *)operand + 6);
    if ( operand_kind != 1 )
    {
      if ( operand_kind == 2 )
      {
        operand_symbol = operand[2];
        *(_DWORD *)(operand_symbol + 8) |= 0x800000u;
        if ( (*(_BYTE *)(operand_symbol + 9) & 3) != 0 )
        {
          owner_or_null = variable_owner(4, (_DWORD *)operand_symbol);
          access_kind = alias_access_kind(operand_symbol, (SdsTypeHeaderCandidate *)(operand_symbol + 24));
          set_owner_access((int)owner_or_null, access_kind, &ccm1q_ref_004a4b70[2 * access_kind], nullptr, nullptr);
          note_use_routing(nullptr, owner_or_null, 0);
          note_use_related(nullptr, owner_or_null, 0);
          note_use_multiplicity(nullptr, owner_or_null, 0);
        }
      }
      else
      {
        ccm_template_error(str_bad_asmt_type);
      }
    }
    result = (int *)*operand;
  }
  return result;
}
