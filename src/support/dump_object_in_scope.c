/* Test the scope bitmap for an object with variant storage. */
#include "compiler_abi.h"
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern char __cdecl ccm_template_error(const char *);
int __cdecl dump_object_in_scope(const SdsSourceScopeOwner *, unsigned int);

int __cdecl dump_object_in_scope(const SdsSourceScopeOwner *owner, unsigned int event_index)
{
    if (!(owner->binding_success_flags & 4))
        return 1;
    const SdsSourceBitmapPayload *payload = owner->source_analysis_or_payload;
    if (!payload) {
        ccm_template_error("object_in_scope");
        return 0;
    }
    SdsBitmapChunk *bitmap = payload->lifetime_descriptor->bitmap;
    return !bitmap || bv_test((unsigned int *)bitmap, event_index);
}
