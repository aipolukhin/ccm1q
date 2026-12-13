/* Emit the reuse trace's expression as a comment in the assembly stream. */
#include "compiler_abi.h"
extern FILE *side_expression(int, int, FILE *);
extern FILE *asm_output;
void dump_assembly_expression(const SdsExpression *);

void dump_assembly_expression(const SdsExpression *expression)
{
    side_expression((int)expression, 0, asm_output);
}
