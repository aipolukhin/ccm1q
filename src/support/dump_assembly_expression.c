/* Emit the reuse trace's expression as a comment in the assembly stream. */
#include "compiler_abi.h"
#include "driver_streams.h"
#include "expression_listing.h"

void dump_assembly_expression(const SdsExpression *);

void dump_assembly_expression(const SdsExpression *expression)
{
    side_expression((SdsExpression *)expression, 0, asm_output);
}
