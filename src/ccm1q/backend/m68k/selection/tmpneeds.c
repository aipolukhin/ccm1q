#include "ccm1q_types.h"
/* Every switch case returns an original pointer-table ADDRESS. Tables
 * remain opaque arrays of pointers with unknown extent. No cell load
 * replaces immediate address materialization. */
extern void **ccm1q_table1[];
extern void **ccm1q_table2[];
extern void **ccm1q_table3[];
extern void **ccm1q_table4[];
extern void **ccm1q_table5[];
extern void **ccm1q_table6[];
extern void **ccm1q_table7[];
extern void **ccm1q_table8[];
extern ccm1q_i8 ccm1q_special_table_mode;
extern char ccm1q_table_failure_text[];
extern ccm1q_u32 __cdecl ccm1q_table_failure(char *, ccm1q_i32);
void ***__cdecl ccm1q_requirement_table(ccm1q_i32);
void ***__cdecl ccm1q_requirement_table(ccm1q_i32 selector)
{
    switch (selector) {
    case 1: return ccm1q_table1;
    case 2: return ccm1q_table2;
    case 3: return ccm1q_table3;
    case 4: return ccm1q_table4;
    case 5: return ccm1q_table5;
    case 6: return ccm1q_table6;
    case 7: return ccm1q_table7;
    case 8: return ccm1q_table8;
    case 9:
        ccm1q_special_table_mode = 1;
        return ccm1q_table1;
    default:
        return (void ***)ccm1q_table_failure(ccm1q_table_failure_text, selector);
    }
}
