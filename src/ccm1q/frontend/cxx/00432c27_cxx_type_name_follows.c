/* 00432c27 cxx_type_name_follows (READ: IDA. Classifies the tokens after an opening parenthesis using the 17-entry dispatch table and a saved declarator lookahead. The caller uses the result to choose a cast or a grouped expression.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern int peek_token(void) __asm__("FUN_0041a8b7");
extern int next_token(void) __asm__("FUN_0041a750");
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved) __asm__("FUN_004323d7");
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved) __asm__("FUN_00432481");
extern int __cdecl cxx_read_type_start(int *token_in_out) __asm__("FUN_00433204");
int __cdecl cxx_type_name_follows(void) __asm__("FUN_00432c27");

int __cdecl cxx_type_name_follows(void)
{
    /* The original table at 004a5a70 puts starts requiring name and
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
    if (type_name_found && next_token() == 13) {
        int nesting_depth = 0;
        for (token = next_token(); ; token = next_token()) {
            switch (token) {
            case 5:
            case 7:
                break;
            case 13:
                ++nesting_depth;
                break;
            case 14:
                if (!nesting_depth) {
                    type_name_found = 1;
                    goto restore_lookahead;
                }
                --nesting_depth;
                break;
            case 15:
                type_name_found = 1;
                goto restore_lookahead;
            case 57:
                type_name_found = !cxx_read_type_start(&token) && token == 7;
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
