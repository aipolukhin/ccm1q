/* 004712e3. Emit the reuse trace's expression as a comment in the assembly stream. */
#include "ccm1q_raw.h"
extern FILE *__cdecl side_expression(int, int, FILE *) __asm__("FUN_00471b9b");
extern FILE *asm_output __asm__("DAT_004a26c0");
void __cdecl dump_assembly_expression(const SdsNodeCandidate *) __asm__("FUN_004712e3");

void __cdecl dump_assembly_expression(const SdsNodeCandidate *expression)
{
    side_expression((int)expression, 0, asm_output);
}
