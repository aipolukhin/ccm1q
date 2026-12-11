/* 00466793. Select the register's assembler name or its deferred placeholder. */
#include "ccm1q_raw.h"

extern char *register_placeholders[] __asm__("PTR_DAT_004ac0a8");
extern char *register_names[] __asm__("PTR_DAT_004abf78");
extern char shift_registers __asm__("DAT_004bd6a0");
char *__cdecl ccm_register_text(unsigned char register_index) __asm__("FUN_00466793");

char *__cdecl ccm_register_text(unsigned char register_index)
{
    return shift_registers ? register_placeholders[register_index] : register_names[register_index];
}
