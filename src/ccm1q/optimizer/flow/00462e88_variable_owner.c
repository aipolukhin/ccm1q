/* 00462e88 variable_owner (READ: a source record's owner: its flag 2 set, a VARIABLE node of it (make_variable_node), ccm_get_expression_owner under the flags) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl make_variable_node(_DWORD *) __asm__("FUN_004555cf");
extern SdsSourceScopeOwnerCandidate *__cdecl ccm_get_expression_owner(SdsNodeCandidate *expression, signed __int8 flags, void *source_record) __asm__("FUN_00462843");
SdsSourceScopeOwnerCandidate *__cdecl variable_owner(signed __int8 flags, _DWORD *source_record) __asm__("FUN_00462e88");

SdsSourceScopeOwnerCandidate *__cdecl variable_owner(signed __int8 flags, _DWORD *source_record)
{
  SdsNodeCandidate *variable_node; // eax

  source_record[2] |= 2u;
  variable_node = (SdsNodeCandidate *)make_variable_node(source_record);
  return ccm_get_expression_owner(variable_node, flags, source_record);
}
