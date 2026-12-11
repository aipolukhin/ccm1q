/* 004745ca. Print each loop, then its children and siblings in tree order. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl print_loop_block(FILE *, const SdsSourceFlowBlockCandidate *, char) __asm__("FUN_004746fe");

typedef struct SdsDumpLoopChunk {
    const struct SdsDumpLoopChunk *next;
    unsigned int count;
    const SdsSourceFlowBlockCandidate *members[24];
    unsigned char flags[24];
} SdsDumpLoopChunk;

typedef struct SdsDumpLoop {
    const struct SdsDumpLoop *parent;
    const struct SdsDumpLoop *sibling;
    const struct SdsDumpLoop *child;
    const SdsSourceFlowBlockCandidate *header;
    const SdsDumpLoopChunk *members;
    unsigned int level;
    unsigned char header_flags;
} SdsDumpLoop;

_Static_assert(__builtin_offsetof(SdsDumpLoop, header_flags) == 24, "loop header flags offset");
_Static_assert(__builtin_offsetof(SdsDumpLoopChunk, flags) == 104, "loop member flags offset");
void __cdecl dump_natural_loop_tree(FILE *, const SdsDumpLoop *) __asm__("FUN_004745ca");

/* O(l + m) time for l loops and m members, O(d) stack for nesting depth d. */
void __cdecl dump_natural_loop_tree(FILE *stream, const SdsDumpLoop *first_loop)
{
    for (const SdsDumpLoop *loop = first_loop; loop; loop = loop->sibling) {
        lib_fprintf(stream, "%4u", loop->level);
        print_loop_block(stream, loop->header, (char)loop->header_flags);
        unsigned int emitted = 0;
        for (const SdsDumpLoopChunk *chunk = loop->members; chunk; chunk = chunk->next) {
            for (unsigned int i = 0; i < chunk->count; ++i) {
                if (emitted && emitted % 6 == 0)
                    lib_fprintf(stream, "\n\t");
                print_loop_block(stream, chunk->members[i], (char)chunk->flags[i]);
                ++emitted;
            }
        }
        lib_fprintf(stream, "\n");
        dump_natural_loop_tree(stream, loop->child);
    }
}
