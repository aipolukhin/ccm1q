/* 004342a4. Return the cached mask of register rules for the given backend type class. */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int ccm1q_ref_004b7f40[32] __asm__("DAT_004b7f40");
extern int register_rules[68] __asm__("DAT_004bc610");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern char ccm1q_ref_004a5d9c __asm__("DAT_004a5d9c");
unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004342a4");

unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeaderCandidate *type_header)
{
  int *i; // [esp+Ch] [ebp-14h]
  int matching_register_mask; // [esp+10h] [ebp-10h]
  int class_index; // [esp+14h] [ebp-Ch]
  int class_bit; // [esp+18h] [ebp-8h]
  int type_class; // [esp+1Ch] [ebp-4h]

  type_class = backend_type_class(type_header);
  if ( !ccm1q_ref_004a5d9c )
  {
    ccm1q_ref_004b7f40[0] = 0;
    class_index = 1;
    class_bit = 2;
    while ( class_index < 32 )
    {
      matching_register_mask = 0;
      for ( i = register_rules; *i; ++i )
      {
        if ( (*(_DWORD *)*i & class_bit) != 0 )
          matching_register_mask |= register_masks[*(unsigned __int8 *)(*i + 6)];
      }
      ccm1q_ref_004b7f40[class_index++] = matching_register_mask;
      class_bit *= 2;
    }
    ccm1q_ref_004a5d9c = 1;
  }
  return ccm1q_ref_004b7f40[type_class];
}
