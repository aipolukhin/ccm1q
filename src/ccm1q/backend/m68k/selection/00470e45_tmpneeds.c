/* 00470e45 tmpneeds (BINARY_TAG: string "tmpneeds"; register-rule lists per $k temporary) */
#include "ccm1q_types.h"
/* Every switch case returns an original pointer-table ADDRESS. Tables
 * remain opaque arrays of pointers with unknown extent. No cell load
 * replaces immediate address materialization. */
extern void **ccm1q_table1[] __asm__("PTR_PTR_004ab4c8");
extern void **ccm1q_table2[] __asm__("PTR_PTR_004ab4d8");
extern void **ccm1q_table3[] __asm__("PTR_PTR_004ab500");
extern void **ccm1q_table4[] __asm__("PTR_PTR_004ab530");
extern void **ccm1q_table5[] __asm__("PTR_PTR_004ab558");
extern void **ccm1q_table6[] __asm__("PTR_PTR_004ab4e8");
extern void **ccm1q_table7[] __asm__("PTR_PTR_004ab518");
extern void **ccm1q_table8[] __asm__("PTR_PTR_004ab4d0");
extern ccm1q_i8 ccm1q_special_table_mode __asm__("DAT_004bcd10");
extern char ccm1q_table_failure_text[] __asm__("s_tmpneeds_%d_004ad060");
extern ccm1q_u32 __cdecl ccm1q_table_failure(char *, ccm1q_i32) __asm__("FUN_0048f790");
void ***__cdecl ccm1q_requirement_table(ccm1q_i32) __asm__("FUN_00470e45");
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
