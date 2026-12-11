/* 0043d125. Retrieve the head of the bucket for the identity modulo 251. */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b81d0[256] __asm__("DAT_004b81d0");
int __cdecl ccm_identity_bucket(unsigned int identity_key) __asm__("FUN_0043d125");

int __cdecl ccm_identity_bucket(unsigned int identity_key)
{
  return ccm1q_ref_004b81d0[identity_key % 0xFB];
}
