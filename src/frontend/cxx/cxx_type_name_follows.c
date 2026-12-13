/* Classifies the tokens after an opening parenthesis using the 17-entry dispatch table and a saved declarator lookahead. The caller uses the result to choose a cast or a grouped expression. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"

extern int peek_token(void);
extern int next_token(void);
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved);
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved);
extern int __cdecl cxx_read_type_start(int *token_in_out);
int __cdecl cxx_type_name_follows(void);

int __cdecl cxx_type_name_follows(void)
{
    /* The original table at cxx_cast_start_tokens puts starts requiring name and
       declarator lookahead in the first eleven positions. */
    static const unsigned char type_start_tokens[] = {
        69, 74, 78, 82, 83, 86, 87, 94, 95, 57, 53, 70, 96, 113, 90, 93, 76
    };
    int token = peek_token();
    unsigned int index = 0;
    while (index < sizeof(type_start_tokens) && type_start_tokens[index] != token)
        ++index;
    if (index == sizeof(type_start_tokens))
        return 0;
    if (index >= 11)
        return 1;

    SdsDeclaratorLookahead saved;
    cxx_begin_declarator_lookahead(&saved);
    token = next_token();
    int type_name_found = cxx_read_type_start(&token);
    if (type_name_found && next_token() == TOKEN_LEFT_PAREN) {
        int nesting_depth = 0;
        for (token = next_token(); ; token = next_token()) {
            switch (token) {
            case TOKEN_AMPERSAND:
            case TOKEN_STAR:
                break;
            case TOKEN_LEFT_PAREN:
                ++nesting_depth;
                break;
            case TOKEN_RIGHT_PAREN:
                if (!nesting_depth) {
                    type_name_found = 1;
                    goto restore_lookahead;
                }
                --nesting_depth;
                break;
            case TOKEN_LEFT_BRACKET:
                type_name_found = 1;
                goto restore_lookahead;
            case TOKEN_IDENTIFIER:
                type_name_found = !cxx_read_type_start(&token) && token == TOKEN_STAR;
                goto restore_lookahead;
            default:
                type_name_found = 0;
                goto restore_lookahead;
            }
        }
    }

restore_lookahead:
    cxx_restore_declarator_lookahead(&saved);
    return type_name_found;
}
