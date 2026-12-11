/* 00449935 sym_to_objn (BINARY_TAG: string sym_to_objn) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern int __cdecl ccm_expression_identity(int a1) __asm__("FUN_0043cf60");
extern int __cdecl ccm_identity_bucket(unsigned int a1) __asm__("FUN_0043d125");
extern int __cdecl ccm_same_expression(int, int) __asm__("FUN_004848f7");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_sym_to_objn[] __asm__("s_sym_to_objn_004a72ec");
SdsSourceScopeOwnerCandidate *__cdecl sym_to_objn(int symbol) __asm__("FUN_00449935");

SdsSourceScopeOwnerCandidate *__cdecl sym_to_objn(int symbol)
{
  int owner; // [esp+10h] [ebp-14h]
  SdsSourceScopeOwnerCandidate *scope_owner; // [esp+10h] [ebp-14h]
  SdsNodeCandidate *variable_node; // [esp+14h] [ebp-10h]
  unsigned int identity; // [esp+18h] [ebp-Ch]

  variable_node = make_variable_node(symbol);
  identity = ccm_expression_identity((int)variable_node);
  for ( owner = ccm_identity_bucket(identity);
        owner && ((*(_BYTE *)(owner + 20) & 6) != 6 || *(_DWORD *)(owner + 16) != identity || !ccm_same_expression((int)variable_node, *(_DWORD *)(owner + 12)));
        owner = *(_DWORD *)(owner + 8) )
  {
    ;
  }
  if ( owner )
    return (SdsSourceScopeOwnerCandidate *)owner;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list_00 )
  {
    if ( (void *)symbol == scope_owner->source_analysis_or_payload_24 )
      return scope_owner;
  }
  if ( *(_BYTE *)(symbol + 20) == 102 )
    ccm_template_error(str_sym_to_objn);
  return nullptr;
}
