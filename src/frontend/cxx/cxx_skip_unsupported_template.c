/* Diagnose the template declaration and consume tokens until the original recovery terminator. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int next_token(void);
extern char __cdecl ccm_raw_template_message(char *message);
extern char str_missing_2[];
extern char str_template_declarations_not_proces[];
int cxx_skip_unsupported_template(void);

/* O(number of skipped tokens) time and O(1) space. */
int cxx_skip_unsupported_template(void)
{
    if (next_token() != TOKEN_LESS)
        ccm_raw_template_message(str_missing_2);
    ccm_raw_template_message(str_template_declarations_not_proces);

    int token;
    do {
        token = next_token();
    } while (token != TOKEN_GREATER && token != TOKEN_SEMICOLON && token != TOKEN_END_OF_FILE);
    return token;
}
