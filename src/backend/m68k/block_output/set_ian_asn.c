#include "ccm1q_types.h"
 


typedef struct ccm1q_index_chunk_prefix {
    struct ccm1q_index_chunk_prefix *next;
    ccm1q_u16 count;
    ccm1q_u8 chunk_metadata[114];
} ccm1q_index_chunk_prefix;
typedef struct ccm1q_index_entry {
    ccm1q_i32 minimum;
    ccm1q_u32 flags;
} ccm1q_index_entry;
typedef char ccm1q_chunk_prefix120[(sizeof(ccm1q_index_chunk_prefix)==120)?1:-1];
typedef char ccm1q_entry8[(sizeof(ccm1q_index_entry)==8)?1:-1];
extern ccm1q_index_chunk_prefix *ccm1q_index_chunks;
extern ccm1q_u32 __cdecl ccm1q_index_failure(char *);
extern char ccm1q_index_failure_text[];
ccm1q_u32 __cdecl ccm1q_index_update(const ccm1q_u32 *, ccm1q_i32, ccm1q_u32);
ccm1q_u32 __cdecl ccm1q_index_update(const ccm1q_u32 *input, ccm1q_i32 minimum, ccm1q_u32 flags)
{
    ccm1q_u32 index = input[6];
    ccm1q_index_chunk_prefix *chunk = ccm1q_index_chunks;
    ccm1q_index_entry *entry;
    while (chunk && chunk->count <= index) {
        index -= chunk->count;
        chunk = chunk->next;
    }
    if (!chunk)
        ccm1q_index_failure(ccm1q_index_failure_text);
    entry = (ccm1q_index_entry *)(chunk + 1) + index;
    entry->flags |= flags;
    if (entry->minimum > minimum) {
        entry->minimum = minimum;
        return (ccm1q_u32)minimum;
    }
    return index;
}
