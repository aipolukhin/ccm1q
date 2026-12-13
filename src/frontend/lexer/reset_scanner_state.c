#include "compiler_abi.h"

extern int token_pushed_back;
extern int newline_seen;
extern int previous_token_line;
extern int current_token_line;
void __cdecl reset_scanner_state(void);

void __cdecl reset_scanner_state(void)
{
    /* An empty scanner starts at a line boundary. */
    token_pushed_back = 0;
    newline_seen = 1;
    previous_token_line = 0;
    current_token_line = 0;
}
