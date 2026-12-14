/* Test the scope bitmap for an object with variant storage. */
#include "compiler_abi.h"
#include "bitmap.h"

char ccm_template_error(const char *);
int dump_object_in_scope(const SdsSourceScopeOwner *, unsigned int);

int dump_object_in_scope(const SdsSourceScopeOwner *owner, unsigned int event_index)
{
    if (!(owner->owner_flags & SDS_OWNER_VARIANT))
        return 1;
    const SdsSourceBitmapPayload *payload = owner->source_analysis_or_payload;
    if (!payload) {
        ccm_template_error("object_in_scope");
        return 0;
    }
    SdsBitmapChunk *bitmap = payload->lifetime_descriptor->bitmap;
    return !bitmap || bv_test(bitmap, event_index);
}
