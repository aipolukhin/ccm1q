/* 0044104c. Return a token with an operator-table entry, or replay the token and return zero. */
#include "ccm1q_types.h"
#include "ccm1q_elf_label.h"

extern int __cdecl next_token(void) CCM1Q_ELF_LABEL(FUN_0041a750);
extern int __cdecl unget_token(void) CCM1Q_ELF_LABEL(FUN_0041a869);
extern const ccm1q_i8 operator_table[] CCM1Q_ELF_LABEL(DAT_004a6750);
unsigned int __cdecl filter_operator_token(int unused_minimum_priority) CCM1Q_ELF_LABEL(FUN_0044104c);

/* The caller pushes the priority word. Precedence filtering happens in the caller. */
unsigned int __cdecl filter_operator_token(int unused_minimum_priority)
{
    unsigned int token;
    (void)unused_minimum_priority;

    token = (unsigned int)next_token();
    if (token < 0x35 && operator_table[2 * token] != 0)
        return token;
    unget_token();
    return 0;
}
