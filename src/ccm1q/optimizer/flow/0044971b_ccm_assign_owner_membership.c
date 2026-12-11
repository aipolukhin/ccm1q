/* 0044971b. Return an existing membership index or append the owner to the membership table. */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_too_many_variables[] __asm__("s_too_many_variables_004a727c");
extern unsigned int membership_count __asm__("DAT_004bd64c");
extern int __cdecl append_index_entry(_DWORD *, int) __asm__("FUN_00449413");
extern _DWORD ccm1q_ref_004b8610[2] __asm__("DAT_004b8610");
unsigned int __cdecl ccm_assign_owner_membership(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_0044971b");

unsigned int __cdecl ccm_assign_owner_membership(SdsSourceScopeOwnerCandidate *owner)
{
  if ( owner->membership_index_20 != -1 )
    return owner->membership_index_20;
  if ( membership_count + 1 >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_variables);
  append_index_entry(ccm1q_ref_004b8610, (int)owner);
  return membership_count++;
}
