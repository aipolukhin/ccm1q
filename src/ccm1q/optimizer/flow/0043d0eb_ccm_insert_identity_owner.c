/* 0043d0eb. Link an owner at the front of the hash bucket for its expression identity. */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b81d0[256] __asm__("DAT_004b81d0");
int __cdecl ccm_insert_identity_owner(int owner_record, unsigned int identity_key) __asm__("FUN_0043d0eb");

int __cdecl ccm_insert_identity_owner(int owner_record, unsigned int identity_key)
{
  *(_DWORD *)(owner_record + 8) = ccm1q_ref_004b81d0[identity_key % 0xFB];
  ccm1q_ref_004b81d0[identity_key % 0xFB] = owner_record;
  return owner_record;
}
