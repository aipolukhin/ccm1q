/* Print each loop, then its children and siblings in tree order. */
#include "compiler_abi.h"
#include "flow_lists.h"

int lib_fprintf(FILE *, const char *, ...);
int print_loop_block(FILE *, const SdsSourceFlowBlock *, char);

/* O(l + m) time for l loops and m members, O(d) stack for nesting depth d. */
void dump_natural_loop_tree(FILE *stream, const SdsLoopRecord *first_loop)
{
    for (const SdsLoopRecord *loop = first_loop; loop; loop = loop->next_sibling) {
        lib_fprintf(stream, "%4u", (unsigned int)loop->depth);
        print_loop_block(stream, loop->entry_block, (char)loop->entry_flags);
        unsigned int emitted = 0;
        for (const SdsLoopMembers *chunk = loop->members; chunk; chunk = chunk->next) {
            for (unsigned int i = 0; i < chunk->count; ++i) {
                if (emitted && emitted % 6 == 0)
                    lib_fprintf(stream, "\n\t");
                print_loop_block(stream, chunk->blocks[i], (char)chunk->flags[i]);
                ++emitted;
            }
        }
        lib_fprintf(stream, "\n");
        dump_natural_loop_tree(stream, loop->first_child);
    }
}
