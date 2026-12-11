/* 00429ceb. Allocate and initialize a source-scope owner. Return the caller's output slot. */
/* IDA 00429ceb. The owner initializer writes the all-ones sentinel to the +0x4c word. This function provides no
 * consumer for that value. */
#include "ccm1q_types.h"
extern void *ccm_owner_pool __asm__("DAT_004a2b50");
extern void *__cdecl ccm_allocate_pool_bytes(void *,int) __asm__("FUN_0048ed0d");
ccm1q_owner_candidate **__cdecl ccm_allocate_owner(ccm1q_owner_candidate **) __asm__("FUN_00429ceb");

/* The returned value is the caller's output-slot address, not the Owner.
   Only five observed fields are initialized. Other bytes stay inherited. */
ccm1q_owner_candidate **__cdecl ccm_allocate_owner(ccm1q_owner_candidate **output)
{
    ccm1q_owner_candidate *owner;
    *output=(ccm1q_owner_candidate *)ccm_allocate_pool_bytes(ccm_owner_pool,100);
    owner=*output;
    owner->ordinal_1c=0xffffffffu;
    owner->membership_20=0xffffffffu;
    owner->unknown_4c=0xffffffffu;
    owner->related_records_50=0;
    owner->related_record_mask_54=0;
    return output;
}
