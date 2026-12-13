#ifndef CCM1Q_SCANNER_TOKEN_SOURCE_H
#define CCM1Q_SCANNER_TOKEN_SOURCE_H

_Static_assert(__builtin_offsetof(ccm1q_scanner_token_view, source_line) == 4,
               "source line in the scanner token view");

/* O(1) time and space. */
static inline int scanner_token_source_line(const ccm1q_scanner_token_view *token)
{
    return token->source_line;
}

#endif
