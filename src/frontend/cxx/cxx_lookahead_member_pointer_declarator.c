/* Test an identifier-led declarator for the token 7 left by qualified type lookahead. Restore the complete scanner and symbol state. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved);
extern int next_token(void);
extern int __cdecl cxx_read_type_start(int *token_in_out);
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved);
int cxx_lookahead_member_pointer_declarator(void);

int cxx_lookahead_member_pointer_declarator(void)
{
    SdsDeclaratorLookahead saved;
    cxx_begin_declarator_lookahead(&saved);
    int token = next_token();
    int is_member_pointer = token == TOKEN_IDENTIFIER && !cxx_read_type_start(&token) && token == TOKEN_STAR;
    cxx_restore_declarator_lookahead(&saved);
    return is_member_pointer;
}
