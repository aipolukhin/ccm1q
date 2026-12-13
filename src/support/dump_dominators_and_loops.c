/* Print the dominator summary followed by the natural-loop tree. */
#include "compiler_abi.h"
#include "flow_lists.h"

int lib_fprintf(FILE *, const char *, ...);
extern FILE debug_output_file;
void dump_dominators_and_loops(const SdsSourceFlowBlock *);

void dump_dominators_and_loops(const SdsSourceFlowBlock *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n\n*********************************************************\n"
                        "Closest Dominators, Loop Levels, and Depth-first Ordering\n"
                        "*********************************************************\n"
                        "             Dominator      Closest        Loop      Depth-first\n"
                        "             Level          Dominator      Level     Order\n"
                        "             =========      =========      =====     ===========\n");
    for (const SdsSourceFlowBlock *block = first_block; block; block = block->next) {
        const unsigned int dominator_level = block->dominator_depth;
        const unsigned int closest = dominator_level == 1 ? (unsigned int)-1 : block->immediate_dominator->dominator_index;
        lib_fprintf(stream, "Block %4u = %4u           ", block->dominator_index, dominator_level);
        if (closest == (unsigned int)-1)
            lib_fprintf(stream, "    ");
        else
            lib_fprintf(stream, "%4u", closest);
        lib_fprintf(stream, "           %4u           %4u\n",
                    block->weight_or_dominator_rank, block->depth_first_order);
    }
    lib_fprintf(stream, "\n");
    if (loop_roots) {
        lib_fprintf(stream, "Level\tHeader\tMembers\n=====\t======\t=======\n");
        dump_natural_loop_tree(stream, loop_roots);
    }
}
