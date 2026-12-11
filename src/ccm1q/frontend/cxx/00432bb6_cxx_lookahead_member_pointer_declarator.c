/* 00432bb6 cxx_lookahead_member_pointer_declarator (READ: IDA. Test an identifier-led declarator for the token 7 left by qualified type lookahead. Restore the complete scanner and symbol state.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved) __asm__("FUN_004323d7");
extern int next_token(void) __asm__("FUN_0041a750");
extern int __cdecl cxx_read_type_start(int *token_in_out) __asm__("FUN_00433204");
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved) __asm__("FUN_00432481");
BOOL cxx_lookahead_member_pointer_declarator(void) __asm__("FUN_00432bb6");

BOOL cxx_lookahead_member_pointer_declarator(void)
{
    SdsDeclaratorLookahead saved;
    cxx_begin_declarator_lookahead(&saved);
    int token = next_token();
    BOOL is_member_pointer = token == 57 && !cxx_read_type_start(&token) && token == 7;
    cxx_restore_declarator_lookahead(&saved);
    return is_member_pointer;
}
