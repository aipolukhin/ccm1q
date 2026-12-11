#ifndef CCM1Q_SCANNER_TOKEN_SOURCE_H
#define CCM1Q_SCANNER_TOKEN_SOURCE_H

/* 0046b58a and 0046bfbe pass the word at +4 to the output line aligner. */
_Static_assert(__builtin_offsetof(ccm1q_scanner_token_view, unknown_04) == 4,
               "source line in the scanner token view");

/* O(1) time and space. The token view stores this word as bytes. */
static inline int scanner_token_source_line(const ccm1q_scanner_token_view *token)
{
    int source_line;
    __builtin_memcpy(&source_line, token->unknown_04, sizeof(source_line));
    return source_line;
}

#endif
