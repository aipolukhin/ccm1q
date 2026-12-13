/* Find the first use linked to a statement and marked live. */
#include "compiler_abi.h"

int *__cdecl first_live_use(unsigned int *definition);

int *__cdecl first_live_use(unsigned int *definition)
{
    if (!definition[1] && *(unsigned char *)(definition[3] + 36) == 7)
        return 0;
    SdsSourceRewriteUse *use = (SdsSourceRewriteUse *)definition[7];
    for (; use; use = use->next)
    {
        if (!use->alias_class && use->owner_identity && use->definition_count)
            return (int *)use;
    }
    return 0;
}
