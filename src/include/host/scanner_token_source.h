#ifndef CCM1Q_SCANNER_TOKEN_SOURCE_H
#define CCM1Q_SCANNER_TOKEN_SOURCE_H

#include "scanner_text.h"

/* O(1) time and space. */
static inline int scanner_token_source_line(const SdsScannedTokenText *token)
{
    return token->position;
}

#endif
