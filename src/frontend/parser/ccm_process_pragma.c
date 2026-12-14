#include "pragma_directives.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_text.h"
#include "scanner_tokens.h"

int lib_strcmp(const char *, const char *);
extern char ignored_pragma_message[];

/* A directive name is compared against the inline part of the scanner text. */
int ccm_process_pragma(void)
{
    SdsTokenBuffer buffer;
    SdsScannedTokenText *token = &buffer.token;
    const PragmaDirective *directive;
    unsigned short kind = ccm_scan_token(token, SCANNER_DIRECTIVE);

    if (kind == TOKEN_IDENTIFIER) {
        for (directive = pragma_directives; directive->spelling; ++directive) {
            if (lib_strcmp(directive->spelling, token->text) == 0) {
                kind = directive->handle();
                goto consume_remainder;
            }
        }
    }
    ccm_pragma_warning(ignored_pragma_message);

consume_remainder:
    while (kind != TOKEN_LINE_BREAK)
        kind = ccm_scan_token(token, SCANNER_DIRECTIVE);
    return kind;
}
