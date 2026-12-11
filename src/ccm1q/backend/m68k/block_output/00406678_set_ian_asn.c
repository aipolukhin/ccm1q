/* 00406678 set_ian_asn (BINARY_TAG: string set_ian_asn) */
#include "ccm1q_types.h"
/* Physical chunk prefix and 8-byte entries, verified in original x86.
 * Index/count traversal is unsigned; entry minimum comparison is SIGNED
 * (CMP then JLE at 0040670a/0040670e). These are separate contracts. */
typedef struct ccm1q_index_chunk_prefix {
    struct ccm1q_index_chunk_prefix *next_00;
    ccm1q_u16 count_04;
    ccm1q_u8 unknown_06[114];
} ccm1q_index_chunk_prefix;
typedef struct ccm1q_index_entry {
    ccm1q_i32 minimum_00;
    ccm1q_u32 flags_04;
} ccm1q_index_entry;
typedef char ccm1q_chunk_prefix120[(sizeof(ccm1q_index_chunk_prefix)==120)?1:-1];
typedef char ccm1q_entry8[(sizeof(ccm1q_index_entry)==8)?1:-1];
extern ccm1q_index_chunk_prefix *ccm1q_index_chunks __asm__("DAT_004bd668");
extern ccm1q_u32 __cdecl ccm1q_index_failure(char *) __asm__("FUN_0048e300");
extern char ccm1q_index_failure_text[] __asm__("s_set_ian_asn_004a1708");
ccm1q_u32 __cdecl ccm1q_index_update(const ccm1q_u32 *, ccm1q_i32, ccm1q_u32) __asm__("FUN_00406678");
ccm1q_u32 __cdecl ccm1q_index_update(const ccm1q_u32 *input, ccm1q_i32 minimum, ccm1q_u32 flags)
{
    ccm1q_u32 index = input[6];
    ccm1q_index_chunk_prefix *chunk = ccm1q_index_chunks;
    ccm1q_index_entry *entry;
    while (chunk && chunk->count_04 <= index) {
        index -= chunk->count_04;
        chunk = chunk->next_00;
    }
    if (!chunk)
        ccm1q_index_failure(ccm1q_index_failure_text);
    entry = (ccm1q_index_entry *)((ccm1q_u8 *)chunk + 120 + index * 8);
    entry->flags_04 |= flags;
    if (entry->minimum_00 > minimum) {
        entry->minimum_00 = minimum;
        return (ccm1q_u32)minimum;
    }
    return index;
}
