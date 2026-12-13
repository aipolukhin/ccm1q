/* Return a token with an operator-table entry, or replay the token and return zero. */
#include "compiler_operators.h"

extern int __cdecl next_token(void);
extern int __cdecl unget_token(void);
unsigned int __cdecl filter_operator_token(int unused_minimum_precedence);

/* The caller pushes the priority word. Precedence filtering happens in the caller. */
unsigned int __cdecl filter_operator_token(int unused_minimum_precedence)
{
    unsigned int token;
    (void)unused_minimum_precedence;

    token = (unsigned int)next_token();
    if (token < TOKEN_SCOPE && operator_rules[token].precedence)
        return token;
    unget_token();
    return TOKEN_NONE;
}
