#ifndef CCM1Q_SCANNER_TOKEN_SOURCE_H
#define CCM1Q_SCANNER_TOKEN_SOURCE_H

#include "scanner_text.h"
#include "scanner_tokens.h"

extern unsigned char pushed_back_token[SCANNER_TOKEN_BYTES];

short ccm_scan_token(SdsScannedTokenText *token, enum ScannerMode mode);
void push_back_token(const SdsScannedTokenText *token);
int copy_white_and_comments(int first_character);
short skip_white_and_comments(int first_character, int stop_at_newline);
void scan_quoted_literal(int quote, int wide);
char copy_quoted_literal(const SdsScannedTokenText *token, int delimiter, int wide);
short scan_number_token(int first_character);
int copy_number_text(const SdsScannedTokenText *token, int first_character);
void out_token(const SdsScannedTokenText *token);

/* O(1) time and space. */
static inline int scanner_token_source_line(const SdsScannedTokenText *token)
{
    return token->position;
}

#endif
