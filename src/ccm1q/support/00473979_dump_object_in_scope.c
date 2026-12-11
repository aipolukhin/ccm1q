/* 00473979. Test the scope bitmap for an object with variant storage. */
#include "ccm1q_raw.h"
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
int __cdecl dump_object_in_scope(const SdsSourceScopeOwnerCandidate *, unsigned int) __asm__("FUN_00473979");

int __cdecl dump_object_in_scope(const SdsSourceScopeOwnerCandidate *owner, unsigned int event_index)
{
    if (!(owner->binding_success_flags_14 & 4))
        return 1;
    const SdsSourceBitmapPayloadCandidate *payload = owner->source_analysis_or_payload_24;
    if (!payload) {
        ccm_template_error("object_in_scope");
        return 0;
    }
    SdsBitmapChunkCandidate *bitmap = payload->descriptor_2c->bitmap_10;
    return !bitmap || bv_test((_DWORD *)bitmap, event_index);
}
