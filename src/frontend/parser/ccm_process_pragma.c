#include "pragma_directives.h"
#include "scanner_text.h"
#include "scanner_tokens.h"

extern short __cdecl ccm_scan_token(unsigned int *, int);
extern int __cdecl lib_strcmp(const char *, const char *);
extern int __cdecl ccm_pragma_warning(char *);
extern char ignored_pragma_message[];

/* A directive name is compared against the inline part of the scanner text. */
int __cdecl ccm_process_pragma(void)
{
    unsigned int buffer[SCANNER_TOKEN_BYTES / sizeof(unsigned int)];
    SdsScannedTokenText *token = (SdsScannedTokenText *)buffer;
    const PragmaDirective *directive;
    unsigned short kind = ccm_scan_token(buffer, SCANNER_DIRECTIVE);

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
        kind = ccm_scan_token(buffer, SCANNER_DIRECTIVE);
    return kind;
}
