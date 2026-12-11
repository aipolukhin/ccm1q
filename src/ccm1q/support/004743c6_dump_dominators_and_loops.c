/* 004743c6. Print the dominator summary followed by the natural-loop tree. */
/* IDA 004743c6. The dominator table prints the +0x48 word next to the weighted count. The print site
 * establishes its width and placement. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
struct SdsDumpLoop;
extern void __cdecl dump_natural_loop_tree(FILE *, const struct SdsDumpLoop *) __asm__("FUN_004745ca");
extern const struct SdsDumpLoop *loop_roots __asm__("DAT_004bd610");
extern FILE debug_output_file __asm__("DAT_004b60a0");
void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlockCandidate *) __asm__("FUN_004743c6");

void __cdecl dump_dominators_and_loops(const SdsSourceFlowBlockCandidate *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n\n*********************************************************\n"
                        "Closest Dominators, Loop Levels, and Depth-first Ordering\n"
                        "*********************************************************\n"
                        "             Dominator      Closest        Loop      Depth-first\n"
                        "             Level          Dominator      Level     Order\n"
                        "             =========      =========      =====     ===========\n");
    for (const SdsSourceFlowBlockCandidate *block = first_block; block; block = block->next) {
        const unsigned int dominator_level = block->signed_relation_order_58;
        const unsigned int closest = dominator_level == 1 ? (unsigned int)-1 : block->ancestor_4c->relation_index_3c;
        lib_fprintf(stream, "Block %4u = %4u           ", block->relation_index_3c, dominator_level);
        if (closest == (unsigned int)-1)
            lib_fprintf(stream, "    ");
        else
            lib_fprintf(stream, "%4u", closest);
        lib_fprintf(stream, "           %4u           %4u\n",
                    block->weighted_count_or_ancestor_rank_8c, block->unknown_48);
    }
    lib_fprintf(stream, "\n");
    if (loop_roots) {
        lib_fprintf(stream, "Level\tHeader\tMembers\n=====\t======\t=======\n");
        dump_natural_loop_tree(stream, loop_roots);
    }
}
